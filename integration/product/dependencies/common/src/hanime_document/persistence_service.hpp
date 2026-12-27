#include "../../core_memory.hpp"
#pragma once

#include "autosave_scheduler.hpp"
#include "cooperative_record_writer.hpp"
#include "document_catalog.hpp"
#include "editor_port.hpp"

#include <array>
#include <algorithm>
#include <cstdint>

namespace hanime::documents {

struct SaveBufferConfig {
  std::size_t body_bytes = kMaxDocumentBytes;
  std::size_t snapshot_bytes = kMaxDocumentBytes;
  char* borrowed_snapshot = nullptr; // Caller retains ownership/lifetime.
  bool retain_snapshot = true;
};

class PersistenceService {
 public:
  PersistenceService(StoragePort& storage, DocumentCatalog& catalog,
                     AutosaveConfig config = {}, SaveBufferConfig buffers = {}) noexcept
      : storage_(storage), catalog_(catalog), records_(storage), scheduler_(config), buffers_(buffers) {}

  Status save(const DocumentId& id, SaveLane lane, const Snapshot& snapshot,
              std::uint64_t* committed_generation = nullptr);
  Status saveView(const DocumentId& id, SaveLane lane, const EditorView& snapshot,
                  std::uint64_t* committed_generation = nullptr);
  Status startBlankInitial(const DocumentId& id, CooperativeRecordWriter& writer, draftor::memory::String& prefix);
  Status saveInitial(const DocumentId& id, const Snapshot& snapshot);
  LoadResult loadLatest(const DocumentId& id);
  // Single-lane reads for the recovery dialog, never invoked by the HUD.
  LoadResult recoveryCopy(const DocumentId&, SaveLane, bool previous=false);
  void checkManualGap(Status position, const EditorPort&);
  Status identifyManualReplacement(const Snapshot& newest, const Snapshot& previous,
                                   ManualReplacement& out);
  bool checkManualHistory(const EditorPort& editor) const noexcept {
    const auto& c=credential_;
    return c.manual_gap || (c.retry.generation &&
        (c.retry.revision!=editor.revision() ||
         (c.retry.generation<c.reopen_generation &&
          (!c.original_view || c.source!=RestoreSource::Auto || c.body_revision!=editor.bodyRevision()))));
  }
  void allowManualReplacement() noexcept { credential_.retry={}; credential_.manual_gap=false; }
  bool manualUnresolved() const noexcept { return credential_.retry.generation || credential_.manual_gap; }
  LoadResult loadLane(const DocumentId& id, SaveLane lane);

  Status savePosition(const DocumentId& id, const Snapshot& body);
  Status savePosition(const DocumentId& id, std::uint64_t body_generation,
                      std::uint32_t text_crc32, std::size_t cursor_byte,
                      VisualAnchor viewport);
  Status readPosition(const DocumentId& id, const Snapshot& body, PositionRecord& value);
  Status applyPosition(const DocumentId& id, Snapshot* body);

  void bindCurrent(const DocumentId& id, std::uint64_t session_serial,
                   std::uint64_t body_generation = 0U,
                   std::uint32_t body_crc32 = 0U,
                   std::uint64_t body_revision = 0U,
                   std::uint64_t latest_body_generation = 0U,
                   RestoreSource body_source = RestoreSource::None,
                   bool original_view = true,
                   bool manual_shadowed = false,
                   std::uint64_t reopen_generation = 0U,
                   bool previous_manual = false) noexcept;
  void requireManualPoint() noexcept { credential_.original_view = false; }
  std::uint64_t knownReopenGeneration(const DocumentId& id,
      std::uint64_t serial, std::uint64_t mount) const noexcept {
    return knownBodyGeneration(id, serial, mount) ? credential_.reopen_generation : 0U;
  }
  Status refreshReopenGeneration(const DocumentId& id, std::uint64_t* out);
  void unbindCurrent() noexcept;
  void onBodyMutation(std::uint32_t now_ms, std::uint64_t body_revision) noexcept;
  void onUserActivity(std::uint32_t now_ms) noexcept {
    scheduler_.onUserActivity(now_ms);
    last_input_activity_ms_ = now_ms;
  }
  // F7 FIX1: a restored snapshot still owns its original view even if
  // POSITION must be repaired. Navigation invalidates that proof separately.
  void requirePositionWrite(std::uint32_t now_ms) noexcept;
  void onPositionChanged(std::uint32_t now_ms) noexcept;
  bool bodySaveDue(std::uint32_t now_ms, const SaveGates& gates,
                   const EditorPort& editor) const noexcept;
  OperationResult tick(std::uint32_t now_ms, const SaveGates& gates, EditorPort& editor);
  OperationResult saveCurrentManual(std::uint32_t now_ms, EditorPort& editor);
  OperationResult saveCurrentAuto(std::uint32_t now_ms, EditorPort& editor);
  OperationResult flushCurrentPosition(EditorPort& editor);

  // S3: manual save reuses the verified cooperative writer and immutable snapshot.
  OperationResult startManualSave(std::uint32_t now_ms, EditorPort& editor,
                                  const ManualReplacement& replacement = {}) {
    if (onlyPositionPending(editor))
      return startPositionJob(now_ms, editor);
    return startBodyJob(now_ms, AutosaveTrigger::Idle, editor, SaveLane::Manual, replacement);
  }
  // Use the existing cooperative AUTO writer before leaving a dirty document.
  OperationResult startAutoSave(std::uint32_t now_ms, EditorPort& editor) {
    return startBodyJob(now_ms, AutosaveTrigger::Idle, editor, SaveLane::Auto);
  }
  // S3 host catches allocation exceptions outside the core. Retire in-flight I/O,
  // keep dirty state and never acknowledge a failed operation.
  void abortForMemoryFailure() {
    if (job_.phase == JobPhase::ServiceBodyWriter &&
        job_.writer.generation() && jobIdentityValid()) {
      credential_.latest_generation = std::max(credential_.latest_generation,
                                               job_.writer.generation());
      credential_.uncertain = true;
    }
    if (job_.phase == JobPhase::ServicePositionWriter && jobIdentityValid())
      credential_.position_floor = std::max(credential_.position_floor,
                                            job_.writer.generation());
    storage_.cooperativeClose();
    job_.writer = CooperativeRecordWriter{};
    resetJob();
  }
  const void* snapshotAllocation() const noexcept { return snapshotData(); }
  std::size_t snapshotCapacity() const noexcept {
    return snapshotData() ? buffers_.snapshot_bytes : 0U;
  }
  std::size_t bodyCapacity() const noexcept { return std::min(buffers_.body_bytes, kMaxDocumentBytes); }
  // A clean AUTO lane or a newer POSITION is insufficient proof for F7.
  // Bound on load and on the writer's acknowledgement, never on keydown.
  bool manualPointCurrent(const EditorPort& editor) const noexcept {
    return credential_.valid && credential_.source == RestoreSource::Manual &&
           credential_.generation == credential_.reopen_generation && !credential_.uncertain &&
           !credential_.manual_shadowed && !manualUnresolved() &&
           credential_.id == current_id_ && credential_.session_serial == session_serial_ &&
           credential_.mount_epoch == catalog_.boundSession().mount_epoch &&
           credential_.body_revision == editor.bodyRevision() && credential_.original_view &&
           catalog_.validateSession() == Status::Ok;
  }
  bool onlyPositionPending(const EditorPort& editor) const noexcept {
    return positionDirty() && !bodyDirty() && manualPointCurrent(editor);
  }
  // The allocator also retains numbers reserved by failed writes. A restored
  // protection snapshot has no body credential, but still carries this floor.
  std::uint64_t knownBodyGeneration(const DocumentId& id, std::uint64_t serial,
                                    std::uint64_t mount) const noexcept {
    if (id != current_id_ || serial != session_serial_ ||
        mount != catalog_.boundSession().mount_epoch ||
        credential_.id != id || credential_.session_serial != serial ||
        credential_.mount_epoch != mount) return 0U;
    return credential_.latest_generation;
  }
  // Logical reopen order is independent of the numeric allocation floor.
  bool olderThanLatest() const noexcept {
    return manualUnresolved() || (credential_.valid && (credential_.manual_shadowed ||
           credential_.generation < credential_.reopen_generation || credential_.uncertain));
  }
  bool matchesReopenBody(const EditorView& current, const Snapshot& target) const noexcept {
    return credential_.valid && !olderThanLatest() &&
           credential_.id == current_id_ && credential_.session_serial == session_serial_ &&
           credential_.mount_epoch == catalog_.boundSession().mount_epoch &&
           credential_.generation == target.generation &&
           credential_.body_revision == current.body_revision &&
           credential_.text_crc32 == target.text_crc32 &&
           current.text == std::string_view(target.text.data(), target.text.size());
  }
  bool bodyDirty() const noexcept { return scheduler_.pending(); }
  bool positionDirty() const noexcept {
    return position_revision_ != committed_position_revision_;
  }
  bool backgroundSaveActive() const noexcept { return job_.kind != JobKind::None; }
  bool backgroundBodySaveActive() const noexcept {
    return job_.kind == JobKind::BodyAuto;
  }
  std::uint32_t firstDirtyMs() const noexcept { return scheduler_.firstDirtyMs(); }

  // Test-fixture compatibility hook. Product document restore/switch paths
  // must use their normal commit/install state machine instead.
  void clearPendingForDiagnosticInstall() noexcept;

 private:
  enum class JobKind : std::uint8_t { None, BodyAuto, PositionOnly };
  enum class JobPhase : std::uint8_t {
    None,
    BodyCrc,
    BuildBodyPrefix,
    StartBodyWriter,
    ServiceBodyWriter,
    AcknowledgeBody,
    BuildPosition,
    StartPositionWriter,
    ServicePositionWriter,
    AcknowledgePosition,
    Finish,
  };
  struct BodyCredential {
    bool valid = false;
    bool original_view = false;
    bool manual_shadowed = false, manual_gap = false;
    CooperativeRecordWriter::ManualReceipt retry{};
    CooperativeRecordWriter::InterruptedHeader manual_header{}, position_header{};
    DocumentId id{};
    std::uint64_t session_serial = 0U;
    std::uint64_t mount_epoch = 0U;
    std::uint64_t generation = 0U;
    std::uint64_t latest_generation = 0U; // Allocation floor, including failures.
    std::uint64_t reopen_generation = 0U; // Highest complete default candidate.
    std::uint64_t trusted[2]{}; // Separate AUTO and MANUAL evidence.
    std::uint64_t position_floor = 0U, protection_floor = 0U;
    bool uncertain = false;
    std::uint32_t text_crc32 = 0U;
    std::uint64_t body_revision = 0U;
    RestoreSource source = RestoreSource::None;
  };
  struct BackgroundJob {
    JobKind kind = JobKind::None;
    SaveLane lane = SaveLane::Auto;
    JobPhase phase = JobPhase::None;
    AutosaveTrigger trigger = AutosaveTrigger::None;
    DocumentId id{};
    std::uint64_t session_serial = 0U;
    std::uint64_t mount_epoch = 0U;
    std::uint64_t editor_revision = 0U;
    std::uint64_t body_revision = 0U;
    std::uint64_t position_revision = 0U;
    std::uint64_t body_generation = 0U;
    std::uint64_t trusted_body_generation = 0U;
    std::uint32_t body_crc32 = 0U;
    std::uint32_t running_crc = 0xFFFFFFFFU;
    std::size_t crc_offset = 0U;
    std::size_t text_size = 0U;
    std::size_t cursor_byte = 0U;
    VisualAnchor viewport{};

    draftor::memory::String snapshot_prefix;
    draftor::memory::String position_payload;
    ManualReplacement replacement{};
    CooperativeRecordWriter writer{};
    bool body_committed = false;
    bool position_committed = false;
    bool diagnostic_recording = false;
    Status terminal_status = Status::Ok;
    const char* terminal_stage = "complete";
    std::uint32_t started_ms = 0U;
    std::uint32_t last_step_ms = 0U;
    std::uint32_t pause_count = 0U;
    std::uint32_t pause_input = 0U;
    std::uint32_t pause_composition = 0U;
    std::uint32_t pause_storage_gate = 0U;
    std::uint32_t service_steps = 0U;
    std::size_t storage_steps = 0U;
    std::size_t cpu_steps = 0U;
    std::size_t write_chunks = 0U;
    std::size_t max_io_request = 0U;
  };

  LoadResult selectBody(const DocumentId& id, const SaveLane* requested);
  OperationResult saveCaptured(std::uint32_t now_ms, SaveLane lane, EditorPort& editor);
  std::uint64_t nextBodyGeneration(const DocumentId& id, Status* status);
  OperationResult startBodyJob(std::uint32_t now_ms, AutosaveTrigger trigger,
                               EditorPort& editor, SaveLane lane = SaveLane::Auto,
                               const ManualReplacement& replacement = {});
  OperationResult startPositionJob(std::uint32_t now_ms, EditorPort& editor);
  OperationResult serviceBackgroundJob(std::uint32_t now_ms, EditorPort& editor);
  OperationResult finishBackgroundJob(std::uint32_t now_ms, EditorPort& editor);
  bool jobIdentityValid() const noexcept;
  bool canService(const SaveGates& gates, const EditorPort& editor) const noexcept;
  void resetJob() noexcept;

  char* snapshotData() const noexcept {
    return buffers_.borrowed_snapshot ? buffers_.borrowed_snapshot : snapshot_.get();
  }
  StoragePort& storage_;
  DocumentCatalog& catalog_;
  RecordStore records_;
  AutosaveScheduler scheduler_;
  DocumentId current_id_{};
  std::uint64_t session_serial_ = 0;
  std::uint64_t latest_dirty_body_revision_ = 0;
  std::uint64_t position_revision_ = 0U;
  std::uint64_t committed_position_revision_ = 0U;
  std::uint32_t position_changed_ms_ = 0;
  std::uint32_t last_input_activity_ms_ = 0U;
  std::uint32_t post_capture_first_dirty_ms_ = 0U;
  BodyCredential credential_{};
  SaveBufferConfig buffers_;
  draftor::memory::ArrayPtr<char> snapshot_;
  BackgroundJob job_{};
};

}  // namespace hanime::documents
