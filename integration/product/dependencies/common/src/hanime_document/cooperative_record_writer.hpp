#include "../../core_memory.hpp"
#pragma once

#include "record_store.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>

namespace hanime::documents {

// Reads and authenticates one slot header without retaining a File operation
// across the public service call.  Each service() performs at most one
// cooperative storage primitive or one bounded CPU transition.
class CooperativeHeaderReader {
 public:
  void start(StoragePort& storage, draftor::memory::String path, RecordKind kind,
             std::size_t max_payload, MediumSession session);
  bool service();
  bool active() const noexcept;
  Status status() const noexcept { return status_; }
  std::size_t fileSize() const noexcept {return file_size_;}
  Status readStatus() const noexcept { return read_status_; }
  std::string_view prefix() const noexcept {
    return {reinterpret_cast<const char*>(bytes_.data()), at_};
  }
  bool lastStepWasStorage() const noexcept { return last_step_storage_; }
  const RecordHeader& header() const noexcept { return header_; }

 private:
  enum class State : std::uint8_t {
    Idle, Open, OpenFailedExists, IsDirectory, Size, Read, Close, Decode, Done
  };
  void finish(Status status) noexcept;

  StoragePort* storage_ = nullptr;
  draftor::memory::String path_;
  RecordKind kind_ = RecordKind::Snapshot;
  std::size_t max_payload_ = 0U;
  MediumSession session_{};
  State state_ = State::Idle;
  Status status_ = Status::NotFound;
  Status read_status_ = Status::NotFound;
  Status after_close_status_ = Status::Ok;
  RecordHeader header_{};
  std::array<std::uint8_t, RecordStore::kHeaderBytes> bytes_{};
  std::size_t file_size_=0;
  std::size_t wanted_ = 0U;
  std::size_t at_ = 0U;
  bool last_step_storage_ = false;
};

// One explicit decision about two complete MANUAL records. Empty for
// ordinary rotation and for a byte-identical retry. Never persisted.
struct ManualReplacement {
  RecordHeader target{}, retained{};
  std::uint8_t slot = 0;
  bool active() const noexcept { return target.generation != 0; }
  static bool matches(const RecordHeader& a, const RecordHeader& b) noexcept {
    return a.generation == b.generation && a.payload_size == b.payload_size &&
           a.payload_crc == b.payload_crc;
  }
  bool matches(const ManualReplacement& other) const noexcept {
    return slot == other.slot && matches(target, other.target) &&
           matches(retained, other.retained);
  }
};

class CooperativeRecordWriter {
 public:
  inline static constexpr std::size_t kChunkBytes = 512U;
  inline static constexpr std::size_t kMaxPayloadParts = 3U;

  // In-memory evidence of a short first header on a previously empty lane.
  // The document owner discards it on rebinding. Never accept a partial record.
  struct InterruptedHeader {
    std::array<char, RecordStore::kHeaderBytes> bytes{};
    std::size_t size = RecordStore::kHeaderBytes;
    bool matches(std::string_view value) const noexcept {
      return size < bytes.size() && value == std::string_view(bytes.data(), size);
    }
  };

  // The owner scopes this receipt to one document, session and mount.
  // No file paths or borrowed text survive a failed write.
  struct ManualReceipt {
    std::uint64_t generation = 0, revision = 0;
    std::uint32_t crc = 0;
    std::uint8_t slot = 0;
    bool closed = false;
  };
  void trackManual(ManualReceipt* receipt, std::uint64_t revision, bool promote,
                   const ManualReplacement& replacement) noexcept {
    // The owning background job outlives its writer.
    replacement_ = replacement.active() ? &replacement : nullptr;
    promote_=promote;
    receipt_=receipt;
    revision_=revision;
  }

  // requested_generation == 0 selects max(valid A/B)+1.  Parts remain
  // caller-owned and must stay immutable until the writer finishes.
  Status start(draftor::memory::String base, RecordKind kind,
               std::uint64_t requested_generation,
               const std::string_view* payload_parts,
               std::size_t part_count, MediumSession session,
               std::uint64_t trusted_generation = 0U,
               InterruptedHeader* first_write = nullptr);
  OperationResult service(StoragePort& storage);
  bool active() const noexcept;
  bool complete() const noexcept { return state_ == State::Done; }
  Status status() const noexcept { return status_; }
  std::uint64_t generation() const noexcept { return generation_; }
  std::uint32_t payloadCrc() const noexcept { return payload_crc_; }
  std::size_t storageSteps() const noexcept { return storage_steps_; }
  std::size_t cpuSteps() const noexcept { return cpu_steps_; }
  std::size_t writeChunks() const noexcept { return write_chunks_; }
  std::size_t maxIoRequest() const noexcept { return max_io_request_; }
  const draftor::memory::String& targetPath() const noexcept { return target_path_; }

 private:
  enum class State : std::uint8_t {
    Idle,
    PayloadCrc,
    BuildHeader,
    PeekAStart,
    PeekA,
    PeekBStart,
    PeekB,
    SelectSlot, ProbeOpen, ProbeSize, ProbeRead, ProbeCheck, ProbeClose,
    DirectoryPlan,
    DirectoryExists,
    DirectoryOpen,
    DirectoryIsDirectory,
    DirectoryClose,
    DirectoryMkdir,
    TargetExists,
    TargetRemove,
    WriteOpen,
    Write,
    Flush,
    WriteClose,
    VerifyOpen,
    VerifyOpenFailedExists,
    VerifyIsDirectory,
    VerifySize,
    VerifyRead,
    VerifyEof,
    VerifyClose,
    Finish,
    FailureClose,
    Done,
  };

  static void crcUpdate(std::uint32_t* crc, const std::uint8_t* bytes,
                        std::size_t count) noexcept;
  bool sessionMatches(const StoragePort& storage) const noexcept;
  void fail(Status status, bool file_open) noexcept;
  void advancePart(std::size_t* part, std::size_t* offset) const noexcept;
  draftor::memory::String parentPath() const;
  bool selectNextDirectory();
  OperationResult working(const char* stage) const noexcept;

  State state_ = State::Idle;
  Status status_ = Status::Ok;
  Status deferred_failure_ = Status::Ok;
  draftor::memory::String base_;
  draftor::memory::String target_path_;
  draftor::memory::String parent_path_;
  draftor::memory::String current_directory_;
  draftor::memory::String header_;
  RecordKind kind_ = RecordKind::Snapshot;
  MediumSession session_{};
  std::uint64_t requested_generation_ = 0U;
  std::uint64_t trusted_generation_ = 0U;
  InterruptedHeader* first_write_ = nullptr;
  ManualReceipt* receipt_ = nullptr;
  const ManualReplacement* replacement_ = nullptr;
  std::uint64_t revision_ = 0;
  bool checking_retry_ = false, rewrite_same_ = false, promote_ = false;
  Status prefix_status_ = Status::Ok;
  std::uint64_t generation_ = 0U;
  std::uint32_t running_crc_ = 0xFFFFFFFFU;
  std::uint32_t payload_crc_ = 0U;
  std::size_t payload_size_ = 0U;
  std::array<std::string_view, kMaxPayloadParts> payload_parts_{};
  std::size_t payload_part_count_ = 0U;
  std::array<std::string_view, kMaxPayloadParts + 1U> record_parts_{};
  std::size_t crc_part_ = 0U;
  std::size_t crc_offset_ = 0U;
  std::size_t io_part_ = 0U;
  std::size_t io_offset_ = 0U;
  std::size_t directory_scan_ = 1U;
  bool directory_planned_=false;
  std::size_t expected_size_ = 0U;
  CooperativeHeaderReader header_reader_{};
  SlotEvidence slots_[2]{};
  bool retry_[2]{}, probe_retry_=false;
  std::uint8_t probe_slot_=0, utf_left_=0;
  std::size_t probe_at_=0, probe_need_=0, probed_=0;
  std::uint32_t text_crc_=0, expected_crc_=0, utf_code_=0, utf_min_=0;
  std::size_t cursor_=0, anchor_=0;
  Status checkBlock();
  std::array<std::uint8_t, kChunkBytes> verify_buffer_{};
  std::size_t storage_steps_ = 0U;
  std::size_t cpu_steps_ = 0U;
  std::size_t write_chunks_ = 0U;
  std::size_t max_io_request_ = 0U;
};

}  // namespace hanime::documents
