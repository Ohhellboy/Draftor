#include "../../core_memory.hpp"
#include "record_store.hpp"
#include "paths.hpp"
#include "record_codec.hpp"
#include "save_diagnostic.hpp"

#include <array>
#include <limits>

namespace hanime::documents {
namespace {

constexpr std::array<char, 8> kMagic{{'H','D','O','C','R','E','C','1'}};
constexpr std::size_t kHeaderBytes = RecordStore::kHeaderBytes;

void put16(draftor::memory::String& out, const std::size_t at, const std::uint16_t value) {
  out[at] = static_cast<char>(value & 0xFFU);
  out[at + 1U] = static_cast<char>((value >> 8U) & 0xFFU);
}
void put32(draftor::memory::String& out, const std::size_t at, const std::uint32_t value) {
  for (std::size_t i = 0; i < 4U; ++i) out[at + i] = static_cast<char>((value >> (8U * i)) & 0xFFU);
}
void put64(draftor::memory::String& out, const std::size_t at, const std::uint64_t value) {
  for (std::size_t i = 0; i < 8U; ++i) out[at + i] = static_cast<char>((value >> (8U * i)) & 0xFFU);
}
std::uint16_t get16(const std::string_view in, const std::size_t at) {
  return static_cast<std::uint16_t>(static_cast<unsigned char>(in[at])) |
         (static_cast<std::uint16_t>(static_cast<unsigned char>(in[at + 1U])) << 8U);
}
std::uint32_t get32(const std::string_view in, const std::size_t at) {
  std::uint32_t value = 0;
  for (std::size_t i = 0; i < 4U; ++i) value |= static_cast<std::uint32_t>(static_cast<unsigned char>(in[at + i])) << (8U * i);
  return value;
}
std::uint64_t get64(const std::string_view in, const std::size_t at) {
  std::uint64_t value = 0;
  for (std::size_t i = 0; i < 8U; ++i) value |= static_cast<std::uint64_t>(static_cast<unsigned char>(in[at + i])) << (8U * i);
  return value;
}

Status decodeHeaderImpl(const std::string_view bytes, const RecordKind expected_kind,
                        const std::size_t max_payload, RecordHeader* out) {
  if (!out || bytes.size() != kHeaderBytes) return Status::Corrupt;
  for (std::size_t i = 0; i < kMagic.size(); ++i) if (bytes[i] != kMagic[i]) return Status::Corrupt;
  // An unfamiliar envelope may use a different header checksum. Keep
  // it untouched. For v01, validate CRC before interpreting its lengths.
  if (get16(bytes, 10U) != 1U) return Status::UnsupportedVersion;
  RecordHeader value{};
  value.generation = get64(bytes, 12U);
  value.payload_size = get32(bytes, 20U);
  value.payload_crc = get32(bytes, 24U);
  const std::uint32_t header_crc = get32(bytes, 28U);
  std::array<char, kHeaderBytes> copy{};
  std::copy(bytes.begin(), bytes.end(), copy.begin());
  std::fill(copy.begin() + 28U, copy.end(), '\0');
  if (save_diag::measured(save_diag::Op::HeaderCrc, copy.size(), [&] { return crc32(std::string_view(copy.data(), copy.size())); }, [](auto) { return 1; }) != header_crc) return Status::Corrupt;
  if (get16(bytes, 8U) != static_cast<std::uint16_t>(expected_kind)) return Status::Corrupt;
  if (value.generation == 0U) return Status::Corrupt;
  if (value.payload_size > max_payload) return Status::TooLarge;
  *out = value;
  return Status::Ok;
}

draftor::memory::String encodeHeaderImpl(const RecordKind kind, const std::uint64_t generation,
                             const std::size_t payload_size,
                             const std::uint32_t payload_crc) {
  if (generation == 0U || payload_size > std::numeric_limits<std::uint32_t>::max()) return {};
  draftor::memory::String header(kHeaderBytes, '\0');
  for (std::size_t i = 0; i < kMagic.size(); ++i) header[i] = kMagic[i];
  put16(header, 8U, static_cast<std::uint16_t>(kind)); put16(header, 10U, 1U);
  put64(header, 12U, generation); put32(header, 20U, static_cast<std::uint32_t>(payload_size));
  put32(header, 24U, payload_crc); put32(header, 28U, 0U); put32(header, 28U, save_diag::measured(save_diag::Op::HeaderCrc, header.size(), [&] { return crc32(header); }, [](auto) { return 1; }));
  return header;
}

Status decodeOwned(draftor::memory::String bytes, const RecordKind kind,
                   const std::size_t max_payload, Record* out) {
  if (!out || bytes.size() < kHeaderBytes) return Status::Corrupt;
  RecordHeader header{};
  const Status header_status = decodeHeaderImpl(std::string_view(bytes).substr(0U, kHeaderBytes),
                                                kind, max_payload, &header);
  if (header_status != Status::Ok) return header_status;
  if (bytes.size() != kHeaderBytes + header.payload_size) return Status::Corrupt;
  const std::string_view payload(bytes.data() + kHeaderBytes, header.payload_size);
  if (save_diag::measured(save_diag::Op::PayloadCrc, payload.size(), [&] { return crc32(payload); }, [](auto) { return 1; }) != header.payload_crc) return Status::Corrupt;
  bytes.erase(0U, kHeaderBytes);
  out->generation = header.generation;
  out->payload = std::move(bytes);
  return Status::Ok;
}

bool unsafe(Status s) {
  return s!=Status::Ok && s!=Status::NotFound && s!=Status::Corrupt;
}
bool sameMount(StoragePort& storage, MediumSession before) {
  const auto now=storage.mediumSession();
  return before.available && now.available && before.mount_epoch==now.mount_epoch;
}
void inspect(StoragePort& storage, std::string_view base, RecordKind kind,
             std::size_t limit, SlotEvidence (&slots)[2]) {
  const auto before=storage.mediumSession();
  for (unsigned i=0;i<2;++i) {
    const auto path=draftor::memory::String(base)+(i?".B":".A");
    auto read=storage.readPrefix(path,kHeaderBytes);
    if (read.status==Status::IoError && sameMount(storage,before))
      read=storage.readPrefix(path,kHeaderBytes);
    auto& slot=slots[i];
    slot.status=read.status==Status::Ok?decodeHeaderImpl(read.bytes,kind,limit,&slot.header):read.status;
    if (!sameMount(storage,before)) {
      slot.status=storage.mediumSession().available?Status::SessionChanged:Status::MediaUnavailable;
      return;
    }
  }
}
Status checkSlot(StoragePort& storage,std::string_view base,RecordKind kind,
                 unsigned i,std::size_t limit,Record& record) {
  const auto before=storage.mediumSession();
  const auto path=draftor::memory::String(base)+(i?".B":".A");
  const auto size=std::min<std::size_t>(limit,SIZE_MAX-kHeaderBytes)+kHeaderBytes;
  auto read=storage.read(path,size);
  if (read.status==Status::IoError && sameMount(storage,before)) read=storage.read(path,size);
  if (!sameMount(storage,before)) return Status::SessionChanged;
  if (read.status!=Status::Ok) return read.status==Status::NotFound?Status::IoError:read.status;
  auto st=decodeOwned(std::move(read.bytes),kind,limit,&record);
  return st==Status::Ok?validateRecord(base,kind,record.payload):st;
}
}  // namespace

std::size_t recordLimit(std::string_view base,RecordKind kind) {
  if (base.substr(0,paths::kDocsPrefix.size())!=paths::kDocsPrefix &&
      (kind==RecordKind::Position || kind==RecordKind::Snapshot)) return kMaxDocumentBytes+128U;
  switch (kind) {
    case RecordKind::Snapshot: return kMaxDocumentBytes+30U;
    case RecordKind::Current: return 64U;
    case RecordKind::Collection: case RecordKind::Position: return 128U;
    case RecordKind::Metadata: return 256U;
    case RecordKind::CreateIntent: return 320U;
    default: return 512U;
  }
}
Status validateRecord(std::string_view base,RecordKind kind,std::string_view b) {
  const bool doc=base.substr(0,paths::kDocsPrefix.size())==paths::kDocsPrefix;
  switch (kind) {
    case RecordKind::Snapshot: {
      if (!doc) return Status::Ok;
      if (b.empty()) return Status::Corrupt;
      if (b[0]!=1) return Status::UnsupportedVersion;
      if (b.size()<30U) return Status::Corrupt;
      const auto text=b.substr(30U);
      if (get32(b,26)>kMaxDocumentBytes) return Status::TooLarge;
      if (get32(b,26)!=text.size() || get64(b,1)>text.size() || get64(b,9)>text.size() ||
          static_cast<unsigned char>(b[17])>1 || get32(b,22)!=crc32(text) || !isValidUtf8(text) ||
          !isUtf8Boundary(text,get64(b,1)) || !isUtf8Boundary(text,get64(b,9))) return Status::Corrupt;
      return Status::Ok;
    }
    case RecordKind::Metadata: {
      DocumentMetadata m; auto st=decodeMetadata(b,&m);
      // Never treat CRC-valid semantic damage as an unfinished-create fragment.
      if (st==Status::Corrupt || (st==Status::Ok && paths::metadata(m.id)!=base)) return Status::Conflict;
      return st;
    }
    case RecordKind::Position: {
      if (!doc) return Status::Ok;
      PositionRecord pos; auto st=decodePosition(b,&pos);
      if (st==Status::Ok && (paths::position(pos.document_id)!=base || !pos.body_generation ||
          pos.cursor_byte>kMaxDocumentBytes || pos.viewport.byte_offset>kMaxDocumentBytes)) return Status::Corrupt;
      return st;
    }
    case RecordKind::Collection: { CollectionState c; return decodeCollection(b,&c); }
    case RecordKind::CreateIntent: { CreateIntent c; return decodeCreateIntent(b,&c); }
    case RecordKind::Current: { CurrentRecord c; return decodeCurrent(b,&c); }
    case RecordKind::Migration: { MigrationRecord c; return decodeMigration(b,&c); }
    case RecordKind::ExternalCreateReceipt: {
      if (b.size()<36U) return Status::Corrupt;
      if (b[0]!=1) return Status::UnsupportedVersion;
      CreateIntent c; auto st=decodeCreateIntent(b.substr(34),&c);
      if (st!=Status::Ok) return st;
      if (!c.active || !c.external_operation || static_cast<unsigned char>(b[1])>5 ||
          !(get64(b,2)|get64(b,10)) || get64(b,18)>kMaxDocumentBytes || get64(b,26)>UINT32_MAX) return Status::Corrupt;
      return Status::Ok;
    }
  }
  return Status::UnsupportedVersion;
}

WritePlan planWrite(const SlotEvidence (&slots)[2]) {
  for (const auto& s: slots) if (unsafe(s.status)) return {s.status};
  const auto maximum=std::max(slots[0].header.generation,slots[1].header.generation);
  for (std::uint8_t i=0;i<2;++i) if (slots[i].status==Status::NotFound) {
    // A short first header carries no generation. Retry that slot while the
    // other is still absent, rather than leaving two unreadable headers.
    if (!maximum && slots[1-i].status==Status::Corrupt)
      return {Status::Ok,std::uint8_t(1-i),maximum};
    return {Status::Ok,i,maximum};
  }
  if (!maximum) return {Status::Corrupt};
  for (std::uint8_t i=0;i<2;++i) if (slots[i].status==Status::Corrupt) return {Status::Ok,i,maximum};
  const std::uint8_t newest=slots[0].header.generation==maximum?0:1;
  for (auto i:{newest,std::uint8_t(1-newest)})
    if (slots[i].complete) return {Status::Ok,std::uint8_t(1-i),maximum};
  return {Status::Busy,newest,maximum};
}

draftor::memory::String RecordStore::encode(const RecordKind kind,
                                const std::uint64_t generation,
                                const std::string_view payload) {
  draftor::memory::String out = encodeHeaderImpl(kind, generation, payload.size(), save_diag::measured(save_diag::Op::PayloadCrc, payload.size(), [&] { return crc32(payload); }, [](auto) { return 1; }));
  if (out.empty()) return {};
  out.append(payload);
  return out;
}

Status RecordStore::decode(const std::string_view bytes,
                           const RecordKind expected_kind,
                           const std::size_t max_payload,
                           Record* out) {
  if (!out || bytes.size() < kHeaderBytes) return Status::Corrupt;
  RecordHeader header{};
  const Status header_status = decodeHeaderImpl(bytes.substr(0U, kHeaderBytes), expected_kind,
                                                max_payload, &header);
  if (header_status != Status::Ok) return header_status;
  if (bytes.size() != kHeaderBytes + header.payload_size) return Status::Corrupt;
  const std::string_view payload = bytes.substr(kHeaderBytes);
  if (save_diag::measured(save_diag::Op::PayloadCrc, payload.size(), [&] { return crc32(payload); }, [](auto) { return 1; }) != header.payload_crc) return Status::Corrupt;
  out->generation = header.generation;
  out->payload.assign(payload.data(), payload.size());
  return Status::Ok;
}

draftor::memory::String RecordStore::encodeHeader(const RecordKind kind,
                                      const std::uint64_t generation,
                                      const std::size_t payload_size,
                                      const std::uint32_t payload_crc) {
  return encodeHeaderImpl(kind, generation, payload_size, payload_crc);
}

Status RecordStore::decodeHeader(const std::string_view bytes,
                                 const RecordKind expected_kind,
                                 const std::size_t max_payload,
                                 RecordHeader* out) noexcept {
  return decodeHeaderImpl(bytes, expected_kind, max_payload, out);
}

PairPeek RecordStore::peekPair(const std::string_view base,
                               const RecordKind kind,
                               const std::size_t max_payload) {
  return save_diag::measuredResult(save_diag::Op::PairPeek, [&]() -> PairPeek {
  SlotEvidence slots[2];
  inspect(storage_,base,kind,std::min(max_payload,recordLimit(base,kind)),slots);
  for (const auto& slot: slots) if (unsafe(slot.status)) return {slot.status};
  const bool valid[2] = {slots[0].status == Status::Ok, slots[1].status == Status::Ok};
  if (valid[0] || valid[1]) {
    const std::uint8_t chosen = valid[0] && valid[1]
        ? (slots[0].header.generation >= slots[1].header.generation ? 0U : 1U)
        : (valid[0] ? 0U : 1U);
    const bool invalid_other = slots[1U - chosen].status != Status::Ok &&
                               slots[1U - chosen].status != Status::NotFound;
    return {invalid_other ? Status::OkDegraded : Status::Ok,
            slots[chosen].header.generation, chosen, valid[1U - chosen], slots[chosen].header.payload_size};
  }
  if (slots[0].status==Status::NotFound && slots[1].status==Status::NotFound) return {Status::NotFound};
  return {Status::Corrupt};

  });
}

PairLoad RecordStore::loadPair(const std::string_view base,
                               const RecordKind kind,
                               const std::size_t max_payload,
                               const std::size_t admitted_payload, const bool previous) {
  return save_diag::measuredResult(save_diag::Op::PairLoad, [&]() -> PairLoad {
  const auto before=storage_.mediumSession();
  const PairPeek peek=peekPair(base,kind,max_payload);
  if (peek.status!=Status::Ok && peek.status!=Status::OkDegraded) return {peek.status};
  if (peek.payload_size>admitted_payload) return {Status::TooLarge};
  // Optional F7 comparison of the second physical slot. Never call a
  // fallback a second version when the nominal head is itself damaged.
  if (previous && !peek.other_header_valid) return {Status::NotFound};
  for (unsigned attempt=previous?1U:0U;attempt<=(peek.other_header_valid?1U:0U);++attempt) {
    Record r;
    const auto st=checkSlot(storage_,base,kind,peek.selected_slot ^ attempt,
        std::min(max_payload,admitted_payload),r);
    if (!sameMount(storage_,before)) return {Status::SessionChanged};
    if (st==Status::Ok) {
      if ((!attempt && r.generation!=peek.generation) || r.generation>peek.generation) return {Status::Conflict};
      if (previous && r.generation>=peek.generation) return {Status::NotFound};
      const bool degraded=attempt || peek.status==Status::OkDegraded;
      return {degraded?Status::OkDegraded:Status::Ok,std::move(r),attempt!=0,degraded,peek.generation};
    }
    if (st!=Status::Corrupt) return {st,{},false,true,peek.generation};
  }
  return {Status::Corrupt,{},false,true,peek.generation};
  });
}

Status RecordStore::commitPair(const std::string_view base,
                               const RecordKind kind,
                               const std::uint64_t generation,
                               const std::string_view payload, std::uint64_t* actual, std::uint64_t* attempted) {
  return commitPairParts(base, kind, generation, &payload, 1U, actual, attempted);
}

Status RecordStore::commitPairParts(const std::string_view base,
                                    const RecordKind kind,
                                    const std::uint64_t generation,
                                    const std::string_view* payload_parts,
                                    const std::size_t part_count, std::uint64_t* actual, std::uint64_t* attempted) {
  return save_diag::measuredStatus(save_diag::Op::PairCommit, [&]() -> Status {
  if (generation == 0U || (!payload_parts && part_count != 0U)) return Status::Conflict;
  std::size_t payload_size = 0U;
  for (std::size_t i = 0; i < part_count; ++i) {
    if (payload_parts[i].size() > std::numeric_limits<std::uint32_t>::max() - payload_size) return Status::TooLarge;
    payload_size += payload_parts[i].size();
  }
  const MediumSession before = storage_.mediumSession();
  if (!before.available) return Status::MediaUnavailable;
  if (part_count>3U) return Status::Conflict;
  SlotEvidence slots[2];
  const auto limit=recordLimit(base,kind);
  if (payload_size>limit) return Status::TooLarge;
  inspect(storage_,base,kind,limit,slots);
  auto plan=planWrite(slots);
  // Preserve unknown payload schemas even in the older snapshot slot.
  // At most two proofs. Missing and provably torn slots need no extra read.
  for (unsigned proofs=0; proofs<2; ++proofs) {
    const bool guard=kind==RecordKind::Snapshot && plan.status==Status::Ok &&
        slots[plan.slot].status==Status::Ok && !slots[plan.slot].complete;
    if (plan.status!=Status::Busy && !guard) break;
    Record old;
    auto& slot=slots[plan.slot];
    slot.status=checkSlot(storage_,base,kind,plan.slot,limit,old);
    if (slot.status==Status::Ok && old.generation!=slot.header.generation) return Status::Conflict;
    slot.complete=slot.status==Status::Ok;
    plan=planWrite(slots);
  }
  if (plan.status!=Status::Ok) return plan.status;
  const auto target=plan.slot;
  if (plan.maximum==UINT64_MAX || (kind==RecordKind::Snapshot && generation<=plan.maximum)) return Status::Conflict;
  const auto next=std::max(generation,plan.maximum+1U);
  const auto header=encodeHeaderImpl(kind,next,payload_size,save_diag::measured(save_diag::Op::PayloadCrc,payload_size,
      [&]{return crc32Parts(payload_parts,part_count);},[](auto){return 1;}));
  if (header.empty()) return Status::TooLarge;
  if (!sameMount(storage_,before)) return Status::SessionChanged;
  const draftor::memory::String path = draftor::memory::String(base) + (target == 0U ? ".A" : ".B");
  if (!storage_.writesTruncate()) {
    const Status removed = storage_.remove(path);
    if (removed != Status::Ok && removed != Status::NotFound) return removed;
  }
  if (storage_.mediumSession().mount_epoch != before.mount_epoch) return Status::SessionChanged;
  std::array<std::string_view, 4> all_parts{};
  if (part_count + 1U > all_parts.size()) return Status::Conflict;
  all_parts[0] = header;
  for (std::size_t i = 0; i < part_count; ++i) all_parts[i + 1U] = payload_parts[i];
  if (attempted) *attempted=next; // The verified generation is returned separately.
  const Status written = storage_.writeParts(path, all_parts.data(), part_count + 1U);
  if (written != Status::Ok) return written;
  if (storage_.mediumSession().mount_epoch != before.mount_epoch) return Status::SessionChanged;
  const auto verified=storage_.verifyParts(path,all_parts.data(),part_count+1U);
  if (!sameMount(storage_,before)) return Status::SessionChanged;
  if (verified==Status::Ok && actual) *actual=next;
  return verified;

  });
}

Status RecordStore::resetUnrecoverablePair(const std::string_view base,
                                           const RecordKind kind,
                                           const std::size_t max_payload) {
  const MediumSession before = storage_.mediumSession();
  if (!before.available) return Status::MediaUnavailable;
  const PairPeek peek = peekPair(base, kind, max_payload);
  if (peek.status == Status::Ok || peek.status == Status::OkDegraded ||
      peek.status == Status::NotFound) return Status::Ok;
  if (peek.status != Status::Corrupt) {
    return peek.status;
  }
  for (const char* suffix : {".A", ".B"}) {
    if (!sameMount(storage_,before)) return Status::SessionChanged;
    const Status removed = storage_.remove(draftor::memory::String(base) + suffix);
    if (removed != Status::Ok && removed != Status::NotFound) return removed;
  }
  return storage_.mediumSession().mount_epoch == before.mount_epoch
      ? Status::Ok : Status::SessionChanged;
}

}  // namespace hanime::documents
