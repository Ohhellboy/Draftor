#include "../../core_memory.hpp"
#include "cooperative_record_writer.hpp"

#include <algorithm>
#include <cstring>
#include <limits>

namespace hanime::documents {

void CooperativeHeaderReader::start(StoragePort& storage, draftor::memory::String path,
                                    const RecordKind kind,
                                    const std::size_t max_payload,
                                    const MediumSession session) {
  storage_ = &storage;
  path_ = std::move(path);
  kind_ = kind;
  max_payload_ = max_payload;
  session_ = session;
  state_ = State::Open;
  status_ = Status::NotFound;
  read_status_ = Status::NotFound;
  after_close_status_ = Status::Ok;
  header_ = {};
  file_size_ = wanted_ = 0U;
  at_ = 0U;
  last_step_storage_ = false;
}

bool CooperativeHeaderReader::active() const noexcept {
  return state_ != State::Idle && state_ != State::Done;
}

void CooperativeHeaderReader::finish(const Status status) noexcept {
  status_ = status;
  state_ = State::Done;
}

bool CooperativeHeaderReader::service() {
  if (!active() || storage_ == nullptr) return false;
  last_step_storage_ = false;
  const MediumSession now = storage_->mediumSession();
  if (!now.available || now.mount_epoch != session_.mount_epoch) {
    finish(now.mount_epoch != session_.mount_epoch ? Status::SessionChanged
                                                   : Status::MediaUnavailable);
    read_status_ = status_;
    return true;
  }

  CooperativeIoResult result{};
  last_step_storage_ = state_ != State::Decode;
  switch (state_) {
    case State::Open:
      result = storage_->cooperativeOpen(path_, CooperativeOpenMode::Read);
      if (result.status == Status::Ok) {
        read_status_ = Status::Ok;
        state_ = State::IsDirectory;
      } else {
        read_status_ = result.status;
        finish(result.status);
      }
      break;
    case State::OpenFailedExists:
      result = storage_->cooperativeExists(path_);
      if (result.status != Status::Ok) {
        read_status_ = result.status;
      } else {
        read_status_ = result.flag ? Status::IoError : Status::NotFound;
      }
      finish(read_status_);
      break;
    case State::IsDirectory:
      result = storage_->cooperativeIsDirectory();
      if (result.status != Status::Ok) after_close_status_ = result.status;
      else if (result.flag) after_close_status_ = Status::IoError;
      state_ = result.status == Status::Ok && !result.flag
          ? State::Size : State::Close;
      break;
    case State::Size:
      result = storage_->cooperativeSize();
      if (result.status != Status::Ok) {
        after_close_status_ = result.status;
        state_ = State::Close;
      } else {
        file_size_ = result.value;
        wanted_ = std::min(result.value, bytes_.size());
        state_ = wanted_ == 0U ? State::Close : State::Read;
      }
      break;
    case State::Read: {
      const std::size_t count = wanted_ - at_;
      result = storage_->cooperativeRead(bytes_.data() + at_, count);
      if (result.status != Status::Ok || result.count == 0U ||
          result.count > count) {
        after_close_status_ = result.status == Status::Ok
            ? Status::IoError : result.status;
        state_ = State::Close;
      } else {
        at_ += result.count;
        if (at_ == wanted_) state_ = State::Close;
      }
      break;
    }
    case State::Close:
      result = storage_->cooperativeClose();
      if (result.status != Status::Ok) after_close_status_ = result.status;
      state_ = after_close_status_ == Status::Ok ? State::Decode : State::Done;
      if (state_ == State::Done) status_ = after_close_status_;
      break;
    case State::Decode:
      status_ = RecordStore::decodeHeader(
          std::string_view(reinterpret_cast<const char*>(bytes_.data()), at_),
          kind_, max_payload_, &header_);
      state_ = State::Done;
      break;
    case State::Idle:
    case State::Done:
      return false;
  }
  return true;
}

Status CooperativeRecordWriter::start(
    draftor::memory::String base, const RecordKind kind,
    const std::uint64_t requested_generation,
    const std::string_view* payload_parts, const std::size_t part_count,
    const MediumSession session, const std::uint64_t trusted_generation,
    InterruptedHeader* first_write) {
  if (active() || base.empty() || session.mount_epoch == 0U ||
      !session.available || (payload_parts == nullptr && part_count != 0U) ||
      part_count > payload_parts_.size()) {
    return Status::Conflict;
  }
  std::size_t total = 0U;
  for (std::size_t i = 0U; i < part_count; ++i) {
    if (payload_parts[i].size() >
        std::numeric_limits<std::uint32_t>::max() - total) {
      return Status::TooLarge;
    }
    total += payload_parts[i].size();
  }
  base_ = std::move(base);
  kind_ = kind;
  requested_generation_ = requested_generation;
  trusted_generation_ = trusted_generation;
  receipt_=nullptr;
  replacement_=nullptr;
  checking_retry_=rewrite_same_=false;
  first_write_ = first_write;
  generation_ = 0U;
  session_ = session;
  payload_size_ = total;
  payload_part_count_ = part_count;
  for (std::size_t i = 0U; i < part_count; ++i) payload_parts_[i] = payload_parts[i];
  running_crc_ = 0xFFFFFFFFU;
  payload_crc_ = 0U;
  crc_part_ = crc_offset_ = io_part_ = io_offset_ = 0U;
  storage_steps_ = cpu_steps_ = write_chunks_ = max_io_request_ = 0U;
  slots_[0]=slots_[1]={};
  retry_[0]=retry_[1]=probe_retry_=false;
  if (total>recordLimit(base_,kind_)) return Status::TooLarge;
  status_ = Status::Ok;
  deferred_failure_ = Status::Ok;
  directory_planned_=false;
  target_path_.clear();
  parent_path_.clear();
  current_directory_.clear();
  header_.clear();
  state_ = State::PayloadCrc;
  return Status::Ok;
}

bool CooperativeRecordWriter::active() const noexcept {
  return state_ != State::Idle && state_ != State::Done;
}

void CooperativeRecordWriter::crcUpdate(std::uint32_t* crc,
                                        const std::uint8_t* bytes,
                                        const std::size_t count) noexcept {
  if (crc == nullptr || (bytes == nullptr && count != 0U)) return;
  for (std::size_t i = 0U; i < count; ++i) {
    *crc ^= bytes[i];
    for (int bit = 0; bit < 8; ++bit) {
      const std::uint32_t mask = 0U - (*crc & 1U);
      *crc = (*crc >> 1U) ^ (0xEDB88320U & mask);
    }
  }
}

bool CooperativeRecordWriter::sessionMatches(
    const StoragePort& storage) const noexcept {
  const MediumSession current = storage.mediumSession();
  return current.available && current.mount_epoch == session_.mount_epoch;
}

void CooperativeRecordWriter::fail(const Status status,
                                   const bool file_open) noexcept {
  deferred_failure_ = status;
  if (file_open && status != Status::SessionChanged &&
      status != Status::MediaUnavailable) {
    state_ = State::FailureClose;
  } else {
    status_ = status;
    state_ = State::Done;
  }
}

void CooperativeRecordWriter::advancePart(std::size_t* part,
                                          std::size_t* offset) const noexcept {
  if (part == nullptr || offset == nullptr) return;
  while (*part < record_parts_.size() &&
         (*part > payload_part_count_ ||
          *offset >= record_parts_[*part].size())) {
    ++*part;
    *offset = 0U;
  }
}

draftor::memory::String CooperativeRecordWriter::parentPath() const {
  const std::size_t slash = target_path_.rfind('/');
  return slash == draftor::memory::String::npos || slash == 0U
      ? draftor::memory::String("/") : target_path_.substr(0U, slash);
}

bool CooperativeRecordWriter::selectNextDirectory() {
  if (directory_scan_ > parent_path_.size()) return false;
  const std::size_t slash = parent_path_.find('/', directory_scan_);
  const std::size_t end = slash == draftor::memory::String::npos
      ? parent_path_.size() : slash;
  current_directory_ = parent_path_.substr(0U, end);
  directory_scan_ = slash == draftor::memory::String::npos
      ? parent_path_.size() + 1U : slash + 1U;
  return !current_directory_.empty();
}

OperationResult CooperativeRecordWriter::working(
    const char* stage) const noexcept {
  return {Status::Busy, stage};
}

// Authenticate the reopened header, then the payload in bounded blocks.
Status CooperativeRecordWriter::checkBlock() {
  const auto& h=slots_[probe_slot_].header;
  const auto* b=verify_buffer_.data();
  const std::string_view block(reinterpret_cast<const char*>(b),probe_need_);
  if (!probed_) {
    RecordHeader actual;
    if (RecordStore::decodeHeader(block,kind_,recordLimit(base_,kind_),&actual)!=Status::Ok ||
        actual.generation!=h.generation || actual.payload_size!=h.payload_size ||
        actual.payload_crc!=h.payload_crc) return Status::IoError;
    probed_=RecordStore::kHeaderBytes;
    if (!h.payload_size) return Status::Corrupt;
    prefix_status_=Status::Ok;
    probe_need_=kind_==RecordKind::Snapshot?std::min<std::size_t>(30U,h.payload_size):h.payload_size;
    return probe_need_>kChunkBytes?Status::TooLarge:Status::Busy;
  }
  crcUpdate(&running_crc_,b,probe_need_);
  if (kind_!=RecordKind::Snapshot || h.payload_size<30U) {
    if (~running_crc_!=h.payload_crc) return Status::Corrupt;
    return validateRecord(base_,kind_,block);
  }
  if (probed_==RecordStore::kHeaderBytes) {
    auto u32=[&](unsigned i){return std::uint32_t(b[i])|(std::uint32_t(b[i+1])<<8)|
      (std::uint32_t(b[i+2])<<16)|(std::uint32_t(b[i+3])<<24);};
    // Only the authenticated outer length controls reads. Unsupported
    // version/size requires a valid payload CRC, just like loadPair().
    if (b[0]!=1U) prefix_status_=Status::UnsupportedVersion;
    else if (u32(26)>kMaxDocumentBytes) prefix_status_=Status::TooLarge;
    else {
      cursor_=u32(1); anchor_=u32(9); expected_crc_=u32(22);
      if (u32(26)!=h.payload_size-30U || u32(5) || u32(13) || b[17]>1U ||
          cursor_>u32(26) || anchor_>u32(26)) prefix_status_=Status::Corrupt;
    }
    text_crc_=UINT32_MAX; utf_left_=0;
  } else if (prefix_status_==Status::Ok) {
    crcUpdate(&text_crc_,b,probe_need_);
    for (std::size_t i=0;i<probe_need_;++i) {
      const auto c=b[i];
      if (utf_left_) {
        const auto offset=probed_+i-RecordStore::kHeaderBytes-30U;
        if ((c&0xC0)!=0x80 || offset==cursor_ || offset==anchor_) return Status::Corrupt;
        utf_code_=(utf_code_<<6)|(c&63);
        if (!--utf_left_ && (utf_code_<utf_min_ || utf_code_>0x10FFFF ||
            (utf_code_>=0xD800 && utf_code_<=0xDFFF))) return Status::Corrupt;
      } else if (c>=0x80) {
        if (c<0xC2 || c>0xF4) return Status::Corrupt;
        utf_left_=c<0xE0?1:c<0xF0?2:3;
        utf_min_=utf_left_==1?0x80:utf_left_==2?0x800:0x10000;
        utf_code_=c & (63U >> utf_left_);
      }
    }
  }
  probed_+=probe_need_;
  probe_need_=std::min<std::size_t>(kChunkBytes,RecordStore::kHeaderBytes+h.payload_size-probed_);
  if (probe_need_) return Status::Busy;
  if (~running_crc_!=h.payload_crc) return Status::Corrupt;
  if (prefix_status_!=Status::Ok) return prefix_status_;
  return !utf_left_ && ~text_crc_==expected_crc_ ? Status::Ok : Status::Corrupt;
}

OperationResult CooperativeRecordWriter::service(StoragePort& storage) {
  if (!active()) return {status_, state_ == State::Done ? "complete" : "idle",
                         status_ == Status::Ok};
  if (!storage.cooperativeSupported()) {
    fail(Status::Conflict, false);
    return {status_, "cooperative_storage"};
  }
  if (!sessionMatches(storage)) {
    const MediumSession current = storage.mediumSession();
    fail(current.mount_epoch != session_.mount_epoch ? Status::SessionChanged
                                                      : Status::MediaUnavailable,
         false);
    return {status_, "mount_epoch"};
  }

  CooperativeIoResult io{};
  switch (state_) {
    case State::PayloadCrc: {
      while (crc_part_ < payload_part_count_ &&
             crc_offset_ >= payload_parts_[crc_part_].size()) {
        ++crc_part_;
        crc_offset_ = 0U;
      }
      if (crc_part_ == payload_part_count_) {
        payload_crc_ = ~running_crc_;
        state_ = State::BuildHeader;
      } else {
        const std::string_view part = payload_parts_[crc_part_];
        const std::size_t count = std::min(kChunkBytes,
                                           part.size() - crc_offset_);
        crcUpdate(&running_crc_, reinterpret_cast<const std::uint8_t*>(
                      part.data() + crc_offset_), count);
        crc_offset_ += count;
      }
      ++cpu_steps_;
      return working("payload_crc");
    }
    case State::BuildHeader:
      // Generation is finalized after the authenticated A/B header peek.
      state_ = State::PeekAStart;
      ++cpu_steps_;
      return working("header_deferred");
    case State::PeekAStart:
    case State::PeekBStart: {
      const bool second=state_==State::PeekBStart;
      header_reader_.start(storage,base_+(second?".B":".A"),kind_,recordLimit(base_,kind_),session_);
      state_=second?State::PeekB:State::PeekA;
      ++cpu_steps_;
      return working(second?"peek_b_start":"peek_a_start");
    }
    case State::PeekA:
    case State::PeekB: {
      const unsigned i=state_==State::PeekB;
      header_reader_.service();
      if (header_reader_.lastStepWasStorage()) ++storage_steps_; else ++cpu_steps_;
      if (!header_reader_.active()) {
        auto& slot=slots_[i];
        slot.status=header_reader_.status();
        slot.header=header_reader_.header();
        if (slot.status==Status::IoError && !retry_[i]) {
          retry_[i]=true; state_=i?State::PeekBStart:State::PeekAStart;
        } else {
          if (slot.status==Status::Ok && header_reader_.fileSize()!=RecordStore::kHeaderBytes+slot.header.payload_size)
            slot.status=Status::Corrupt;
          if (!i && first_write_ && slot.status==Status::Corrupt && header_reader_.readStatus()==Status::Ok &&
              first_write_->size < first_write_->bytes.size()) {
            if (!first_write_->matches(header_reader_.prefix())) {
              fail(Status::Conflict,false);
              return {status_,"first_header_changed"};
            }
            slot.status=Status::NotFound;
          }
          state_=i?State::SelectSlot:State::PeekBStart;
        }
      }
      return working(i?"peek_b":"peek_a");
    }
    case State::ProbeOpen:
      io=storage.cooperativeOpen(base_+(probe_slot_?".B":".A"),CooperativeOpenMode::Read);
      ++storage_steps_;
      if (io.status==Status::Ok) state_=State::ProbeSize;
      else if (io.status==Status::IoError && !probe_retry_) probe_retry_=true;
      else fail(io.status==Status::NotFound?Status::IoError:io.status,false);
      return working("preserve_open");
    case State::ProbeSize:
      io=storage.cooperativeSize(); ++storage_steps_;
      if (io.status!=Status::Ok || io.value!=RecordStore::kHeaderBytes+slots_[probe_slot_].header.payload_size) {
        deferred_failure_=io.status==Status::Ok?Status::IoError:io.status;
        state_=State::ProbeClose;
      } else {
        probe_at_=probed_=0; probe_need_=RecordStore::kHeaderBytes;
        running_crc_=UINT32_MAX; state_=State::ProbeRead;
      }
      return working("preserve_size");
    case State::ProbeRead: {
      const auto count=probe_need_-probe_at_;
      io=storage.cooperativeRead(verify_buffer_.data()+probe_at_,count);
      ++storage_steps_; max_io_request_=std::max(max_io_request_,count);
      if (io.status!=Status::Ok || !io.count || io.count>count) {
        deferred_failure_=io.status==Status::Ok?Status::IoError:io.status;
        state_=State::ProbeClose;
      } else if ((probe_at_+=io.count)==probe_need_) state_=State::ProbeCheck;
      return working("preserve_read");
    }
    case State::ProbeCheck:
      ++cpu_steps_; deferred_failure_=checkBlock(); probe_at_=0;
      state_=deferred_failure_==Status::Busy?State::ProbeRead:State::ProbeClose;
      return working("preserve_check");
    case State::ProbeClose: {
      io=storage.cooperativeClose(); ++storage_steps_;
      const auto st=io.status==Status::Ok?deferred_failure_:io.status;
      deferred_failure_=Status::Ok;
      if (st==Status::IoError && !probe_retry_) { probe_retry_=true; state_=State::ProbeOpen; }
      else if (st==Status::Ok || st==Status::Corrupt) {
        slots_[probe_slot_].status=st;
        slots_[probe_slot_].complete=st==Status::Ok;
        state_=State::SelectSlot;
      } else fail(st,false);
      return working("preserve_close");
    }
    case State::SelectSlot: {
      for (unsigned i=0;i<2;++i) {
        auto& slot=slots_[i];
        if (!replacement_ && slot.status==Status::Ok && trusted_generation_ && slot.header.generation==trusted_generation_ &&
            slots_[1-i].header.generation!=trusted_generation_) slot.complete=true;
      }
      // A fully written, unacknowledged MANUAL is not permission to
      // truncate the previous point. Recheck all bytes before doing I/O
      // to the existing file, and never fall through to another slot.
      const bool retry=!replacement_ && receipt_ && receipt_->generation;
      auto plan=planWrite(slots_);
      if (replacement_) {
        // Consent is single-use and names one slot. Re-prove both complete
        // payloads after Enter. Never redirect this write to the survivor.
        const auto target = replacement_->slot;
        if (target > 1 || slots_[0].status != Status::Ok || slots_[1].status != Status::Ok ||
            !ManualReplacement::matches(slots_[target].header, replacement_->target) ||
            !ManualReplacement::matches(slots_[1-target].header, replacement_->retained) ||
            replacement_->retained.generation >= replacement_->target.generation) {
          fail(Status::StaleToken, false);
          return {status_, "replacement_changed"};
        }
        if (!slots_[1-target].complete || !slots_[target].complete) {
          probe_slot_ = slots_[1-target].complete ? target : 1-target;
          state_ = State::ProbeOpen;
          ++cpu_steps_;
          return working("replacement_check");
        }
        plan = {Status::Ok, target, plan.maximum};
      } else if (retry && (plan.status==Status::Ok || plan.status==Status::Busy)) {
        const auto& slot=slots_[receipt_->slot];
        if (slot.status!=Status::Ok || slot.header.generation!=receipt_->generation ||
            slot.header.generation!=plan.maximum || slot.header.payload_crc!=receipt_->crc ||
            payload_crc_!=receipt_->crc || slot.header.payload_size!=payload_size_ ||
            receipt_->revision!=revision_) {
          fail(Status::Conflict,false);
          return {status_,"manual_changed"};
        }
        plan={Status::Ok,receipt_->slot,plan.maximum};
        checking_retry_=true;
      }
      // Proving the candidate's format must never revoke the point that
      // this session already acknowledged. Both files may now be readable.
      if (!replacement_ && !retry && plan.status==Status::Ok && trusted_generation_ &&
          slots_[plan.slot].complete && slots_[plan.slot].header.generation==trusted_generation_ &&
          slots_[1-plan.slot].complete && slots_[1-plan.slot].header.generation!=trusted_generation_)
        plan.slot=1-plan.slot;
      const bool guard=!retry && kind_==RecordKind::Snapshot && plan.status==Status::Ok &&
          slots_[plan.slot].status==Status::Ok && !slots_[plan.slot].complete;
      if (plan.status==Status::Busy || guard) {
        probe_slot_=plan.slot; state_=State::ProbeOpen; ++cpu_steps_;
        return working("preserve_slot");
      }
      if (plan.status!=Status::Ok) {fail(plan.status,false);return {status_,"slot_select"};}
      const auto maximum=plan.maximum;
      if (maximum) first_write_=nullptr;
      if (retry) generation_=receipt_->generation;
      else if (requested_generation_ == 0U) {
        if (maximum == std::numeric_limits<std::uint64_t>::max()) {
          fail(Status::Conflict, false);
          return {status_, "generation"};
        }
        generation_ = maximum + 1U;
      } else {
        if (requested_generation_ <= maximum) {
          fail(Status::Conflict, false);
          return {status_, "generation"};
        }
        generation_ = requested_generation_;
      }
      const auto target=plan.slot;
      target_path_ = base_ + (target == 0U ? ".A" : ".B");
      header_ = RecordStore::encodeHeader(kind_, generation_, payload_size_,
                                          payload_crc_);
      if (header_.empty()) {
        fail(Status::TooLarge, false);
        return {status_, "header"};
      }
      record_parts_[0] = header_;
      for (std::size_t i = 0U; i < payload_part_count_; ++i) {
        record_parts_[i + 1U] = payload_parts_[i];
      }
      expected_size_ = header_.size() + payload_size_;
      parent_path_ = parentPath();
      directory_scan_ = 1U;
      state_ = checking_retry_ ? State::VerifyOpen :
          (storage.writesTruncate() ? State::WriteOpen : State::DirectoryPlan);
      ++cpu_steps_;
      return working("slot_selected");
    }
    case State::DirectoryPlan:
      directory_planned_=true;
      if (selectNextDirectory()) state_ = State::DirectoryExists;
      else state_ = storage.writesTruncate() ? State::WriteOpen : State::TargetExists;
      ++cpu_steps_;
      return working("directory_plan");
    case State::DirectoryExists:
      io = storage.cooperativeExists(current_directory_);
      ++storage_steps_;
      if (io.status != Status::Ok) fail(io.status, false);
      else if(io.flag&&io.value==1U)state_=State::DirectoryPlan;
      else if(io.flag&&io.value==2U)fail(Status::IoError,false);
      else state_ = io.flag ? State::DirectoryOpen : State::DirectoryMkdir;
      return working("directory_exists");
    case State::DirectoryOpen:
      io = storage.cooperativeOpen(current_directory_, CooperativeOpenMode::Read);
      ++storage_steps_;
      if (io.status != Status::Ok) fail(io.status, false);
      else state_ = State::DirectoryIsDirectory;
      return working("directory_open");
    case State::DirectoryIsDirectory:
      io = storage.cooperativeIsDirectory();
      ++storage_steps_;
      if (io.status != Status::Ok) fail(io.status, true);
      else {
        if (!io.flag) deferred_failure_ = Status::IoError;
        state_ = State::DirectoryClose;
      }
      return working("directory_isdir");
    case State::DirectoryClose:
      io = storage.cooperativeClose();
      ++storage_steps_;
      if (io.status != Status::Ok) fail(io.status, false);
      else if (deferred_failure_ != Status::Ok) fail(deferred_failure_, false);
      else state_ = State::DirectoryPlan;
      deferred_failure_ = Status::Ok;
      return working("directory_close");
    case State::DirectoryMkdir:
      io = storage.cooperativeMkdir(current_directory_);
      ++storage_steps_;
      if (io.status != Status::Ok) fail(io.status, false);
      else state_ = State::DirectoryPlan;
      return working("directory_mkdir");
    case State::TargetExists:
      io = storage.cooperativeExists(target_path_);
      ++storage_steps_;
      if (io.status != Status::Ok) fail(io.status, false);
      else state_ = io.flag ? State::TargetRemove : State::WriteOpen;
      return working("target_exists");
    case State::TargetRemove:
      io = storage.cooperativeRemove(target_path_);
      ++storage_steps_;
      if (io.status != Status::Ok) fail(io.status, false);
      else state_ = State::WriteOpen;
      return working("target_remove");
    case State::WriteOpen:
      io = storage.cooperativeOpen(target_path_, rewrite_same_ ? CooperativeOpenMode::RewriteSame : CooperativeOpenMode::Write);
      ++storage_steps_;
      // Fast path matches synchronous writeParts: existing parents need no
      // directory probes. One failed open may create missing parents, once.
      if(io.status!=Status::Ok&&!rewrite_same_&&storage.writesTruncate()&&!directory_planned_){state_=State::DirectoryPlan;}
      else if (io.status != Status::Ok) fail(io.status, false);
      else {
        // A stale confirmation or failed open must not consume the old
        // receipt. Opening this exact target supersedes that attempt.
        if (replacement_) *receipt_ = {};
        io_part_ = io_offset_ = 0U;
        state_ = State::Write;
      }
      return working("write_open");
    case State::Write: {
      advancePart(&io_part_, &io_offset_);
      if (io_part_ > payload_part_count_) {
        if (receipt_) *receipt_={generation_,revision_,payload_crc_,
            std::uint8_t(target_path_.back()=='B'),false};
        state_ = State::Flush;
        ++cpu_steps_;
        return working("write_complete");
      }
      const std::string_view part = record_parts_[io_part_];
      const std::size_t count = std::min(kChunkBytes,
                                         part.size() - io_offset_);
      io = storage.cooperativeWrite(
          reinterpret_cast<const std::uint8_t*>(part.data() + io_offset_),
          count);
      ++storage_steps_;
      ++write_chunks_;
      max_io_request_ = std::max(max_io_request_, count);
      if (first_write_ && io_part_ == 0U) {
        first_write_->size = first_write_->bytes.size();
        if (io.status == Status::IoError && io.count < count && count == first_write_->bytes.size()) {
          std::memcpy(first_write_->bytes.data(), part.data(), io.count);
          first_write_->size = io.count;
        }
      }
      if (io.status != Status::Ok || io.count != count) {
        fail(io.status == Status::Ok ? Status::IoError : io.status, true);
      } else {
        io_offset_ += count;
      }
      return working("write_chunk");
    }
    case State::Flush:
      io = storage.cooperativeFlush();
      ++storage_steps_;
      if (io.status != Status::Ok) fail(io.status, true);
      else state_ = State::WriteClose;
      return working("flush");
    case State::WriteClose:
      io = storage.cooperativeClose();
      ++storage_steps_;
      if (io.status != Status::Ok) fail(io.status, false);
      else {
        if (receipt_) receipt_->closed=true; // all data, flush and close succeeded
        state_ = State::VerifyOpen;
      }
      return working("write_close");
    case State::VerifyOpen:
      io = storage.cooperativeOpen(target_path_, CooperativeOpenMode::Read);
      ++storage_steps_;
      if (io.status == Status::IoError) state_ = State::VerifyOpenFailedExists;
      else if (io.status != Status::Ok) fail(io.status, false);
      else state_ = State::VerifyIsDirectory;
      return working("verify_open");
    case State::VerifyOpenFailedExists:
      io = storage.cooperativeExists(target_path_);
      ++storage_steps_;
      fail(io.status != Status::Ok ? io.status
                                   : (io.flag ? Status::IoError
                                              : Status::NotFound), false);
      return {status_, "verify_exists"};
    case State::VerifyIsDirectory:
      io = storage.cooperativeIsDirectory();
      ++storage_steps_;
      if (io.status != Status::Ok || io.flag) {
        deferred_failure_ = io.status == Status::Ok ? Status::IoError : io.status;
        state_ = State::VerifyClose;
      } else state_ = State::VerifySize;
      return working("verify_isdir");
    case State::VerifySize:
      io = storage.cooperativeSize();
      ++storage_steps_;
      if (io.status != Status::Ok || io.value != expected_size_) {
        deferred_failure_ = io.status == Status::Ok ? Status::IoError : io.status;
        state_ = State::VerifyClose;
      } else {
        io_part_ = io_offset_ = 0U;
        state_ = State::VerifyRead;
      }
      return working("verify_size");
    case State::VerifyRead: {
      advancePart(&io_part_, &io_offset_);
      if (io_part_ > payload_part_count_) {
        state_ = State::VerifyEof;
        ++cpu_steps_;
        return working("verify_payload_complete");
      }
      const std::string_view part = record_parts_[io_part_];
      const std::size_t count = std::min(kChunkBytes,
                                         part.size() - io_offset_);
      io = storage.cooperativeRead(verify_buffer_.data(), count);
      ++storage_steps_;
      max_io_request_ = std::max(max_io_request_, count);
      if (io.status != Status::Ok || io.count == 0U || io.count > count ||
          std::memcmp(verify_buffer_.data(), part.data() + io_offset_,
                      io.count) != 0) {
        deferred_failure_ = io.status == Status::Ok ? Status::IoError : io.status;
        state_ = State::VerifyClose;
      } else {
        io_offset_ += io.count;
      }
      return working("verify_chunk");
    }
    case State::VerifyEof:
      io = storage.cooperativeRead(verify_buffer_.data(), 1U);
      ++storage_steps_;
      if (io.status != Status::Ok || io.count != 0U) {
        deferred_failure_ = io.status == Status::Ok ? Status::IoError : io.status;
      }
      state_ = State::VerifyClose;
      return working("verify_eof");
    case State::VerifyClose:
      io = storage.cooperativeClose();
      ++storage_steps_;
      if (io.status != Status::Ok) deferred_failure_ = io.status;
      state_ = deferred_failure_ == Status::Ok ? State::Finish : State::Done;
      if (checking_retry_ && state_==State::Finish) {
        checking_retry_=false;
        // A read alone can finish only a previously synced and closed write.
        if (promote_) {
          // A later acknowledged AUTO already has the exact same revision.
          // Renumber the proved duplicate, never the older MANUAL slot.
          if (requested_generation_<=generation_) {
            fail(Status::Conflict,false);
            return {status_,"manual_order"};
          }
          generation_=requested_generation_;
          header_=RecordStore::encodeHeader(kind_,generation_,payload_size_,payload_crc_);
          record_parts_[0]=header_;
          *receipt_={}; // the newer AUTO also protects this body
        }
        if (promote_ || !receipt_->closed) {
          rewrite_same_=true;
          state_=State::WriteOpen;
        }
      }
      status_ = deferred_failure_;
      return working("verify_close");
    case State::Finish:
      status_ = Status::Ok;
      state_ = State::Done;
      ++cpu_steps_;
      return {Status::Ok, "complete", true};
    case State::FailureClose:
      io = storage.cooperativeClose();
      ++storage_steps_;
      status_ = io.status == Status::Ok ? deferred_failure_ : io.status;
      state_ = State::Done;
      return {status_, "failure_close"};
    case State::Idle:
    case State::Done:
      break;
  }
  return {status_, state_ == State::Done ? "complete" : "working",
          status_ == Status::Ok && state_ == State::Done};
}

}  // namespace hanime::documents
