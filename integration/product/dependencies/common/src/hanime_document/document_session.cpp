#include "../../core_memory.hpp"
#include "document_session.hpp"

namespace hanime::documents {
namespace {
// Preserve whether applying the optional POSITION changed the F7 view.
struct StoredView {
  explicit StoredView(const Snapshot& s) : cursor(s.cursor_byte), anchor(s.viewport) {}
  template <class View> bool matches(const View& s) const {
    return cursor == s.cursor_byte && anchor.byte_offset == s.viewport.byte_offset &&
           anchor.affinity == s.viewport.affinity && anchor.layout_revision == s.viewport.layout_revision;
  }
  std::size_t cursor;
  VisualAnchor anchor;
};
class BusyGuard {
 public:
  explicit BusyGuard(bool& busy) : busy_(busy) { busy_ = true; }
  ~BusyGuard() { busy_ = false; }
 private: bool& busy_;
};
bool success(const Status s) { return s == Status::Ok || s == Status::OkDegraded; }
}  // namespace

void retireRestoreToken(RestoreToken* const token) noexcept {
  if (!token) return;
  draftor::memory::String retired_text;
  retired_text.swap(token->target.text);
  token->valid = false;
  token->token_serial = 0U;
  token->document_id = {};
  token->editor_revision = 0U;
  token->session_serial = 0U;
  token->mount_epoch = 0U;
  token->latest_body_generation = 0U;
  token->command = RestoreCommand::Latest;
  token->target.text.clear();
  token->target.cursor_byte = 0U;
  token->target.viewport = {};
  token->target.generation = 0U;
  token->target.text_crc32 = 0U;
  token->target_source = RestoreSource::None;
  token->replacement = {};
  token->manual_auto_tie = false;
  token->previous = token->replace_protection = token->keep_protection = false;
  token->protection_generation = token->protection_crc = 0;
  token->reopen_generation = token->divergence_byte = 0;
}

// SAVE_R2. Only the installed editor owns a retry. Never enqueue an old ID.
void DocumentSession::installed(bool confirmed, bool conflict, std::size_t difference) noexcept {
  pointer_epoch_ = catalog_.boundSession().mount_epoch;
  pointer_pending_ = !confirmed;
  if (confirmed) confirmed_current_ = current_id_;
  conflict_ = conflict;
  difference_ = difference;
  restored_choice_ = manual_preview_ = discard_ = false;
}

OperationResult DocumentSession::repairCurrent() {
  if (!pointer_pending_) return {Status::Ok, "current_clean", false, true};
  const auto serial = session_serial_;
  const auto id = current_id_;
  const auto valid = [&]() {
    return serial == session_serial_ && id == current_id_ &&
           pointer_epoch_ == catalog_.boundSession().mount_epoch &&
           catalog_.validateSession() == Status::Ok;
  };
  if (!valid()) return {Status::SessionChanged, "current_identity"};
  CurrentRecord next{};
  next.has_current = !id.empty();
  next.document_id = id;
  if (catalog_.commitCurrent(next) != Status::Ok || !valid())
    return {Status::Partial, "current_record"};
  confirmed_current_ = id;
  pointer_pending_ = false;
  return {Status::Ok, "current_repaired", false, true};
}

// SAVE_R2.1: the one F8 entry is the newest validated PROTECT, not
// whichever of the two files will be physically truncated next.
Status DocumentSession::prepareManualPoint(RestoreToken* question, bool consent,
                                            ManualReplacement* approved) {
  if (approved) *approved = {};
  const bool risk=persistence_.checkManualHistory(editor_);
  if ((!conflict_ || persistence_.manualUnresolved()) && !risk) return consent ? Status::StaleToken : Status::Ok;
  if (catalog_.validateSession()!=Status::Ok) return Status::SessionChanged;
  auto permit=[&](Snapshot& prior,std::uint64_t replacement,bool protection) {
    if (!question) return Status::ConfirmationRequired;
    auto& q=*question;
    if (consent) {
      if (!q.valid || q.document_id!=current_id_ || q.session_serial!=session_serial_ ||
          q.editor_revision!=editor_.revision() || q.mount_epoch!=catalog_.boundSession().mount_epoch ||
          q.replace_protection!=protection || q.reopen_generation!=replacement ||
          q.target.generation!=prior.generation || q.target.text!=prior.text ||
          !StoredView(q.target).matches(prior)) return Status::StaleToken;
      return Status::Ok;
    }
    q.valid=true; q.document_id=current_id_; q.session_serial=session_serial_;
    q.editor_revision=editor_.revision(); q.mount_epoch=catalog_.boundSession().mount_epoch;
    q.replace_protection=protection; q.reopen_generation=replacement; q.target=std::move(prior);
    return Status::ConfirmationRequired;
  };
  if (risk) {
    auto latest=persistence_.recoveryCopy(current_id_,SaveLane::Manual);
    if (!success(latest.status)) return latest.status;
    auto old=persistence_.recoveryCopy(current_id_,SaveLane::Manual,true);
    if (success(old.status) && old.snapshot.generation<latest.snapshot.generation) {
      // Two complete versions compete with a new edit. Preserve the last
      // confirmed point and ask about the actual, unconfirmed candidate.
      ManualReplacement pair{};
      const auto status = persistence_.identifyManualReplacement(latest.snapshot, old.snapshot, pair);
      if (status != Status::Ok) return status;
      if (consent && (!approved || !question || !pair.matches(question->replacement)))
        return Status::StaleToken;
      const auto choice = permit(latest.snapshot, old.snapshot.generation, false);
      if (!consent && question) question->replacement = pair;
      if (choice != Status::Ok) return choice;
      *approved = pair;
      return Status::Ok;
    }
    if (!success(old.status) && old.status!=Status::NotFound && old.status!=Status::Corrupt)
      return old.status;
    if (consent) return Status::StaleToken;
    // With only one intact version the ordinary writer uses the spare.
    persistence_.allowManualReplacement();
  }
  if (!conflict_) return Status::Ok;
  EditorView current{};
  if (editor_.capture(&current)!=Status::Ok) return Status::Conflict;
  {
    auto chosen=persistence_.loadLane(current_id_,manual_preview_?SaveLane::Manual:SaveLane::Auto);
    if (!success(chosen.status)) return chosen.status;
    if (!chosen.manual_auto_tie || current.text!=std::string_view(chosen.snapshot.text) ||
        chosen.snapshot.generation!=persistence_.knownReopenGeneration(current_id_,session_serial_,
            catalog_.boundSession().mount_epoch)) return Status::Conflict;
  }
  // Choosing either lane by any route has exactly the same protection rule.
  auto other=persistence_.recoveryCopy(current_id_,manual_preview_?SaveLane::Auto:SaveLane::Manual);
  if (!success(other.status)) return other.status;
  if (other.snapshot.generation!=persistence_.knownReopenGeneration(current_id_,session_serial_,
      catalog_.boundSession().mount_epoch)) return Status::Conflict;
  auto old=persistence_.recoveryCopy(current_id_,SaveLane::Protection);
  if (success(old.status)) {
    if (old.snapshot.text==other.snapshot.text && StoredView(old.snapshot).matches(other.snapshot)) {
      persistence_.requireManualPoint();
      return Status::Ok;
    }
    auto s=permit(old.snapshot,other.snapshot.generation,true);
    if (s!=Status::Ok) return s;
  } else if (old.status!=Status::NotFound && old.status!=Status::Corrupt) return old.status;
  const auto saved=persistence_.save(current_id_,SaveLane::Protection,other.snapshot);
  if (saved!=Status::Ok) return saved;
  persistence_.requireManualPoint();
  return Status::Ok;
}

void DocumentSession::manualConfirmed() noexcept {
  conflict_ = manual_preview_ = restored_choice_ = discard_ = false;
}

OperationResult DocumentSession::previewOther(std::uint32_t now_ms) {
  if (!conflict_ || persistence_.backgroundSaveActive()) return {Status::Busy, "preview"};
  RestoreToken token;
  auto prepared = prepareRestore(manual_preview_ ? RestoreCommand::Latest : RestoreCommand::Manual, &token);
  if (prepared != Status::ConfirmationRequired) return {prepared, "preview_read"};
  if (!token.manual_auto_tie) return {Status::Conflict, "preview_changed"};
  BusyGuard preview(preview_only_);
  return confirmRestore(&token, now_ms);
}

static bool unavailablePosition(Status s) {
  return s == Status::IoError || s == Status::SessionChanged ||
         s == Status::MediaUnavailable || s == Status::UnsupportedVersion || s == Status::TooLarge;
}

OperationResult DocumentSession::startupRestore() {
  if (busy_) return {Status::Busy, "start"};
  BusyGuard guard(busy_);
  const Status initialized = catalog_.initialize(); if (!success(initialized)) return {initialized, "collection"};
  CurrentRecord current{}; const Status loaded = catalog_.loadCurrent(&current);
  if (loaded==Status::Corrupt) return {Status::NoCurrentDocument,"current_damaged"};
  if (loaded == Status::NotFound || (success(loaded) && !current.has_current)) return {Status::NoCurrentDocument, "current_record"};
  if (!success(loaded)) return {loaded, "current_record"};
  DocumentMetadata meta{}; const Status got = catalog_.get(current.document_id, &meta);
  if (!success(got)) return {got, "current_target"};
  if (meta.area != DocumentArea::Normal) return {Status::NoCurrentDocument, "current_target"};
  LoadResult body = persistence_.loadLatest(current.document_id); if (!success(body.status)) return {body.status, "body_load"};
  const StoredView stored(body.snapshot);
  const Status position = persistence_.applyPosition(current.document_id, &body.snapshot);
  if (unavailablePosition(position)) return {position, "position_read"};
  const bool original_view = stored.matches(body.snapshot);
  // Position is optional: an imported snapshot already owns a valid default
  // cursor/viewport. Missing POSITION is not a failed body save. Other read,
  // validation and degraded-record outcomes must remain visible.
  const std::uint64_t body_generation = body.snapshot.generation;
  const std::uint32_t body_crc32 = body.snapshot.text_crc32;
  const Status installed = editor_.install(&body.snapshot); if (installed != Status::Ok) return {Status::InstallFailed, "editor_install"};
  current_id_ = current.document_id; ++session_serial_;
  this->installed(loaded == Status::Ok, body.manual_auto_tie, body.divergence_byte);
  editor_.onDocumentActivated(current_id_);
  persistence_.bindCurrent(current_id_, session_serial_, body_generation,
                           body_crc32, editor_.bodyRevision(),
                           body.latest_body_generation, body.source, original_view,
                           false, body.reopen_generation);
  persistence_.checkManualGap(position,editor_);
  if (position != Status::Ok && position != Status::NotFound) {
    persistence_.requirePositionWrite(0);
    return {Status::OkDegraded, position == Status::OkDegraded
        ? "position_degraded" : "position_fallback", false, true};
  }
  if (body.status == Status::OkDegraded)
    return {Status::OkDegraded, "body_recovered", false, true};
  if (initialized == Status::OkDegraded || loaded == Status::OkDegraded ||
      got == Status::OkDegraded)
    return {Status::OkDegraded, "metadata_recovered", false, true};
  return {Status::Ok, position == Status::NotFound ? "position_default" : "complete",
          false, true};
}

OperationResult DocumentSession::saveOutgoingIfDirty(const std::uint32_t now_ms) {
  if (persistence_.backgroundSaveActive()) return {Status::Busy, "background_save"};
  if (currentPending()) {
    const auto repaired = repairCurrent();
    if (!repaired) return repaired;
  }
  if (!hasCurrent()) return {Status::Ok, "clean"};
  if (restored_choice_ && !discard_) return {Status::ConfirmationRequired, "leave_restore"};
  if (restored_choice_ || conflict_) return {Status::Ok, "leave_preview"};
  if (persistence_.bodyDirty()) {
    return persistence_.saveCurrentAuto(now_ms, editor_);
  }
  if (persistence_.positionDirty()) {
    return persistence_.flushCurrentPosition(editor_);
  }
  return {Status::Ok, "clean"};
}

OperationResult DocumentSession::installAndCommitCurrent(
    const DocumentId& id, Snapshot prepared, const bool touch_order,
    const std::uint64_t latest_body_generation,
    const RestoreSource body_source, const bool original_view,
    std::uint64_t reopen, bool conflict, std::size_t difference) {
  const std::uint64_t body_generation = prepared.generation;
  const std::uint32_t body_crc32 = prepared.text_crc32;
  const Status installed = editor_.install(&prepared); if (installed != Status::Ok) return {Status::InstallFailed, "editor_install"};
  current_id_ = id; ++session_serial_;
  this->installed(false, conflict, difference);
  editor_.onDocumentActivated(current_id_);
  persistence_.bindCurrent(current_id_, session_serial_, body_generation,
                           body_crc32, editor_.bodyRevision(),
                           latest_body_generation, body_source, original_view, false, reopen);
  Status touch = Status::Ok; if (touch_order) touch = catalog_.touchOpened(id);
  const auto pointer = repairCurrent();
  if (!pointer) return pointer;
  if (touch != Status::Ok) return {Status::Partial, "opened_order", false, true};
  return {Status::Ok, "complete", false, true};
}

OperationResult DocumentSession::open(const DocumentId& id, const std::uint32_t now_ms) {
  if (busy_) return {Status::Busy, "start"};
  BusyGuard guard(busy_);
  if (id.empty()) return {Status::NotFound, "target"};
  if (id == current_id_) return {Status::Ok, "same_document"};
  if (editor_.compositionActive()) return {Status::CompositionActive, "composition"};
  if (editor_.inputQueuePending()) return {Status::Busy, "input_queue"};
  const std::uint64_t outgoing_revision = editor_.revision();
  const OperationResult saved = saveOutgoingIfDirty(now_ms); if (!saved) return {saved.status, "outgoing_save"};
  if (editor_.revision() != outgoing_revision && persistence_.bodyDirty()) return {Status::Conflict, "outgoing_revision"};
  DocumentMetadata target{}; const Status got = catalog_.get(id, &target);
  if (!success(got) || target.area != DocumentArea::Normal) return {success(got) ? Status::NotFound : got, "target_metadata"};
  LoadResult loaded = persistence_.loadLatest(id); if (!success(loaded.status)) return {loaded.status, "target_load"};
  const StoredView stored(loaded.snapshot);
  const auto position = persistence_.applyPosition(id, &loaded.snapshot);
  if (unavailablePosition(position)) return {position, "position_read"};
  const bool original_view = stored.matches(loaded.snapshot);
  if (editor_.revision() != outgoing_revision) return {Status::Conflict, "preinstall_revision"};
  auto result = installAndCommitCurrent(id, std::move(loaded.snapshot), true,
      loaded.latest_body_generation, loaded.source, original_view, loaded.reopen_generation,
      loaded.manual_auto_tie, loaded.divergence_byte);
  if (id==current_id_) persistence_.checkManualGap(position,editor_);
  if (id == current_id_ && position != Status::Ok && position != Status::NotFound) {
    persistence_.requirePositionWrite(now_ms);
    if (result) return {Status::OkDegraded, "position_fallback", false, true};
  }
  if (result && loaded.status == Status::OkDegraded)
    return {Status::OkDegraded, "body_recovered", false, true};
  return result;
}

const char* DocumentSession::createStage() const noexcept {
  static const char* names[]={"idle","reserve_plan","collection","intent","initial_auto","publish","clear_intent","install","current","finish"};
  return names[static_cast<unsigned>(create_phase_)];
}
void DocumentSession::abortCreate() noexcept {
  if(external_create_)return;
  if(creating())catalog_.abortCreateRecord();
  create_writer_={};create_intent_={};draftor::memory::String{}.swap(create_name_);draftor::memory::String{}.swap(create_payload_);
  create_phase_=CreatePhase::Idle;create_writing_=false;busy_=false;
}
OperationResult DocumentSession::startCreate(std::string_view name,std::uint32_t now_ms) {
  if(busy_)return {Status::Busy,"start"};
  if(editor_.compositionActive())return {Status::CompositionActive,"composition"};
  if(editor_.inputQueuePending())return {Status::Busy,"input_queue"};
  if(name.size()>kMaxNameBytes)return {Status::InvalidName,"create_name"};
  const auto outgoing=saveOutgoingIfDirty(now_ms);if(!outgoing)return outgoing;
  if(!catalog_.cooperativeCreateSupported())return create(name,now_ms);
  create_name_.assign(name);create_revision_=editor_.revision();create_intent_={};
  create_generation_=0;create_resumed_=create_writing_=create_published_=create_restart_=false;
  create_phase_=CreatePhase::Plan;busy_=true;
  return {Status::Busy,"create_started"};
}
OperationResult DocumentSession::advanceCreate() {
  if(!creating())return {Status::Conflict,"no_create"};
  const char* stage=createStage();
  auto fail=[&](Status status){const bool published=create_published_;abortCreate();return OperationResult{status,stage,published,false};};
  auto valid=catalog_.validateSession();if(valid!=Status::Ok)return fail(valid);
  if(create_writing_){
    const auto step=catalog_.serviceCreateRecord(create_writer_);
    if(create_writer_.active())return {Status::Busy,stage};
    if(step.status!=Status::Ok){
      if(create_phase_==CreatePhase::Publish){DocumentMetadata actual;auto got=catalog_.get(create_intent_.metadata.id,&actual);
        if((got==Status::Ok||got==Status::OkDegraded)&&actual.name==create_intent_.metadata.name){create_published_=true;return fail(Status::Partial);}}
      return fail(create_phase_==CreatePhase::Current||create_published_?Status::Partial:step.status);
    }
    if(create_phase_==CreatePhase::Publish){create_published_=true;catalog_.publishedCreate(create_intent_,create_writer_.generation());}
    create_writer_={};create_writing_=false;create_payload_.clear();
    if(create_phase_==CreatePhase::Clear&&create_restart_){create_restart_=false;create_published_=false;create_phase_=CreatePhase::Plan;}
    else create_phase_=static_cast<CreatePhase>(static_cast<unsigned>(create_phase_)+1);
    return {Status::Busy,stage};
  }
  if(create_phase_==CreatePhase::Plan){
    const auto planned=catalog_.planCreate(create_name_,&create_intent_,&create_generation_,&create_resumed_);
    if(!success(planned))return fail(planned);
    if(create_resumed_&&create_intent_.metadata.area==DocumentArea::Trash){
      create_restart_=true;create_phase_=CreatePhase::Clear; // finish old intent, never reopen a trashed document
    }else create_phase_=create_resumed_?CreatePhase::Initial:CreatePhase::Collection;
    return {Status::Busy,stage};
  }
  if(create_phase_==CreatePhase::Install){
    if(editor_.revision()!=create_revision_)return fail(Status::Conflict);
    Snapshot prepared;prepared.generation=1;prepared.text_crc32=crc32(prepared.text);
    std::uint64_t latest=1,reopen=1;RestoreSource source=RestoreSource::Auto;
    bool tie=false;std::size_t difference=0;
    if(create_resumed_){auto loaded=persistence_.loadLatest(create_intent_.metadata.id);if(!success(loaded.status))return fail(loaded.status);
      tie=loaded.manual_auto_tie;difference=loaded.divergence_byte;reopen=loaded.reopen_generation;
      prepared=std::move(loaded.snapshot);latest=loaded.latest_body_generation;source=loaded.source;}
    const auto generation=prepared.generation;const auto crc=prepared.text_crc32;
    if(editor_.install(&prepared)!=Status::Ok)return fail(Status::InstallFailed);
    current_id_=create_intent_.metadata.id;++session_serial_;this->installed(false,tie,difference);
    editor_.onDocumentActivated(current_id_);
    persistence_.bindCurrent(current_id_,session_serial_,generation,crc,editor_.bodyRevision(),latest,source,true,false,reopen);
    create_phase_=CreatePhase::Current;return {Status::Busy,stage};
  }
  if(create_phase_==CreatePhase::Finish){
    if(current_id_!=create_intent_.metadata.id || pointer_epoch_!=catalog_.boundSession().mount_epoch)
      return fail(Status::SessionChanged);
    confirmed_current_=current_id_;pointer_pending_=false;
    create_phase_=CreatePhase::Idle;abortCreate();return {Status::Ok,"complete",true,true};}
  Status started=Status::Conflict;
  using R=DocumentCatalog::CreateRecord;
  switch(create_phase_){
  case CreatePhase::Collection:started=catalog_.startCreateRecord(R::Collection,create_intent_,create_generation_,create_writer_,create_payload_);break;
  case CreatePhase::Intent:started=catalog_.startCreateRecord(R::Intent,create_intent_,create_generation_,create_writer_,create_payload_);break;
  case CreatePhase::Initial:
    if(create_resumed_){Snapshot blank;started=persistence_.saveInitial(create_intent_.metadata.id,blank);}
    else started=persistence_.startBlankInitial(create_intent_.metadata.id,create_writer_,create_payload_);
    break;
  case CreatePhase::Publish:started=catalog_.startCreateRecord(R::Metadata,create_intent_,create_generation_,create_writer_,create_payload_);break;
  case CreatePhase::Clear:started=catalog_.startCreateRecord(R::ClearIntent,create_intent_,create_generation_-(create_resumed_?1:0),create_writer_,create_payload_);break;
  case CreatePhase::Current:started=catalog_.startCreateRecord(R::Current,create_intent_,create_generation_,create_writer_,create_payload_);break;
  default:break;
  }
  if(started!=Status::Ok&&started!=Status::Busy)return fail(started);
  create_writing_=create_writer_.active();
  if(!create_writing_){if(create_phase_==CreatePhase::Publish)create_published_=true;create_phase_=static_cast<CreatePhase>(static_cast<unsigned>(create_phase_)+1);}
  return {Status::Busy,stage};
}

OperationResult DocumentSession::create(const std::string_view name, const std::uint32_t now_ms, DocumentId* created_id) {
  if(busy_)return {Status::Busy,"start"};
  if(catalog_.cooperativeCreateSupported()){
    auto result=startCreate(name,now_ms);while(creating())result=advanceCreate();
    if(created_id&&result)*created_id=current_id_;
    return result;
  }
  if (busy_) return {Status::Busy, "start"};
  BusyGuard guard(busy_);
  if (editor_.compositionActive()) return {Status::CompositionActive, "composition"};
  if (editor_.inputQueuePending()) return {Status::Busy, "input_queue"};
  const OperationResult outgoing = saveOutgoingIfDirty(now_ms); if (!outgoing) return {outgoing.status, "outgoing_save"};
  CreateIntent intent{}; const Status reserved = catalog_.reserveCreate(name, &intent); if (!success(reserved)) return {reserved, "create_reserve"};
  Snapshot blank{}; blank.text_crc32 = crc32(blank.text);
  const Status initial = persistence_.saveInitial(intent.metadata.id, blank); if (initial != Status::Ok) return {initial, "create_blank"};
  const Status published = catalog_.publishCreate(intent); if (published != Status::Ok) return {published, "create_publish", true, false};
  if (created_id) *created_id = intent.metadata.id;
  LoadResult loaded = persistence_.loadLatest(intent.metadata.id); if (!success(loaded.status)) return {loaded.status, "create_reload", true, false};
  return installAndCommitCurrent(intent.metadata.id, std::move(loaded.snapshot), false,
                                 loaded.latest_body_generation, loaded.source, true, loaded.reopen_generation,
                                 loaded.manual_auto_tie, loaded.divergence_byte);
}

OperationResult DocumentSession::moveToTrash(const DocumentId& id, const std::uint32_t now_ms) {
  if (busy_) return {Status::Busy, "start"};
  BusyGuard guard(busy_);
  DocumentMetadata meta{}; const Status got = catalog_.get(id, &meta); if (!success(got)) return {got, "metadata"};
  const bool current = id == current_id_;
  if (meta.area == DocumentArea::Trash && !current) return {Status::Ok, "already_trashed"};
  if (current && meta.area!=DocumentArea::Trash) {
    if (editor_.compositionActive()) return {Status::CompositionActive, "composition"};
    if (editor_.inputQueuePending()) return {Status::Busy, "input_queue"};
    const OperationResult saved = saveOutgoingIfDirty(now_ms); if (!saved) return {saved.status, "current_save"};
  }
  Status moved = catalog_.setArea(id, DocumentArea::Trash);
  if (moved!=Status::Ok && moved!=Status::Partial) {
    if (!current) return {moved,"trash_metadata"};
    DocumentMetadata actual;
    auto found=catalog_.get(id,&actual);
    if (!success(found)) {
      // Attribution unknown. Drop the editor identity, not the card's
      // pointer. F2 can rescan the list and reopen after the error clears.
      catalog_.invalidateCache();
      current_id_={}; ++session_serial_; persistence_.unbindCurrent();
      this->installed(true);
      return {found,"trash_unknown"};
    }
    if (actual.area!=DocumentArea::Trash) return {moved,"trash_metadata"};
    moved=Status::Partial;
  }
  if (!current) return {moved, moved == Status::Ok ? "complete" : "trash_metadata_visible"};
  current_id_ = {}; ++session_serial_; persistence_.unbindCurrent();
  this->installed(false);
  const Status cleared = repairCurrent().status;
  return {cleared == Status::Ok && moved == Status::Ok ? Status::Ok : Status::Partial,
          cleared == Status::Ok ? "complete" : "current_record", true, cleared == Status::Ok};
}

OperationResult DocumentSession::restoreFromTrash(const DocumentId& id) {
  if (busy_) return {Status::Busy, "start"};
  BusyGuard guard(busy_);
  DocumentMetadata meta{}; const Status got = catalog_.get(id, &meta); if (!success(got)) return {got, "metadata"};
  if (meta.area == DocumentArea::Normal) return {Status::Ok, "already_normal"};
  const Status restored = catalog_.setArea(id, DocumentArea::Normal);
  return {restored, restored == Status::Ok ? "complete" : "restore_metadata"};
}

LoadResult DocumentSession::loadRestoreTarget(const RestoreCommand command) {
  if (!hasCurrent()) return {Status::NoCurrentDocument};
  if (command == RestoreCommand::Latest) return persistence_.loadLatest(current_id_);
  if (command == RestoreCommand::Manual) {
    LoadResult result = persistence_.loadLane(current_id_, SaveLane::Manual);
    if (result.status == Status::NotFound) result.status = Status::NoManualVersion;
    return result;
  }
  return persistence_.loadLane(current_id_, SaveLane::Protection);
}

Status DocumentSession::prepareRestore(const RestoreCommand command, RestoreToken* out, bool previous) {
  if (!out) return Status::Conflict;
  if (busy_) return Status::Busy;
  if (!hasCurrent()) return Status::NoCurrentDocument;
  if (editor_.compositionActive()) return Status::CompositionActive;
  if (editor_.inputQueuePending()) return Status::Busy;
  if (conflict_ && command==RestoreCommand::BeforeRollback) return Status::Conflict;
  LoadResult target = loadRestoreTarget(command); if (!success(target.status)) return target.status;
  if (conflict_ && !target.manual_auto_tie) return Status::Conflict;
  if (previous) {
    if (command!=RestoreCommand::Manual || target.manual_auto_tie) return Status::Conflict;
    auto old=persistence_.recoveryCopy(current_id_,SaveLane::Manual,true);
    if (!success(old.status)) return old.status;
    if (old.snapshot.generation>=target.snapshot.generation) return Status::NotFound;
    target.snapshot=std::move(old.snapshot);
  }
  RestoreToken token{}; token.valid = true; token.token_serial = ++token_serial_; token.document_id = current_id_;
  token.editor_revision = editor_.revision(); token.session_serial = session_serial_;
  token.mount_epoch = catalog_.boundSession().mount_epoch; token.command = command;
  token.previous=previous;
  if (!target.manual_auto_tie && command!=RestoreCommand::BeforeRollback) {
    auto old=persistence_.recoveryCopy(current_id_,SaveLane::Protection);
    if (success(old.status)) {
      token.protection_generation=old.snapshot.generation;
      token.protection_crc=old.snapshot.text_crc32;
      EditorView current{};
      const auto captured=editor_.capture(&current);
      if (captured!=Status::Ok) return captured;
      // A clean, already reachable body need not displace the only F8
      // entry. This also covers L, repeated F7 and an unsaved F8 restore.
      token.keep_protection=!persistence_.bodyDirty() || current.text==std::string_view(old.snapshot.text);
      token.replace_protection=!token.keep_protection;
    } else if (old.status!=Status::NotFound && old.status!=Status::Corrupt) return old.status;
  }
  token.latest_body_generation = target.latest_body_generation;
  token.manual_auto_tie = target.manual_auto_tie;
  token.reopen_generation = target.reopen_generation;
  token.divergence_byte = target.divergence_byte;
  token.target = std::move(target.snapshot); token.target_source = target.source; *out = std::move(token);
  return Status::ConfirmationRequired;
}

OperationResult DocumentSession::confirmRestore(RestoreToken* token, const std::uint32_t now_ms) {
  if (busy_ || persistence_.backgroundSaveActive()) return {Status::Busy, "start"};
  BusyGuard guard(busy_);
  if (!token || !token->valid || !token->token_serial || token->token_serial != token_serial_ || token->document_id != current_id_ ||
      token->session_serial != session_serial_ || token->mount_epoch != catalog_.boundSession().mount_epoch ||
      token->editor_revision != editor_.revision()) return {Status::StaleToken, "token"};
  if (editor_.compositionActive()) return {Status::CompositionActive, "composition"};
  EditorView current{}; const Status captured = editor_.capture(&current); if (captured != Status::Ok) return {captured, "capture"};
  if (catalog_.validateSession() != Status::Ok) return {Status::SessionChanged, "restore_mount"};
  std::uint64_t reopen = token->reopen_generation;
  const auto refreshed = persistence_.refreshReopenGeneration(current_id_, &reopen);
  if (!success(refreshed)) return {refreshed, "restore_recheck"};
  reopen = std::max(reopen, persistence_.knownReopenGeneration(current_id_, session_serial_, token->mount_epoch));
  // A preview, including F7 from either side of a tie, never publishes
  // anything. F8 itself must remain recoverable even after an immediate reset.
  if (token->command==RestoreCommand::BeforeRollback) {
    if (conflict_) return {Status::Conflict,"preview"};
    if (persistence_.bodyDirty() && current.text!=std::string_view(token->target.text))
      return {Status::Conflict,"save_before_f8"};
    const auto old=persistence_.recoveryCopy(current_id_,SaveLane::Protection);
    if (!success(old.status) || old.snapshot.generation!=token->target.generation ||
        old.snapshot.text!=token->target.text || !StoredView(old.snapshot).matches(token->target))
      return {Status::StaleToken,"protect_changed"};
  } else if (!token->manual_auto_tie && !preview_only_ && !token->keep_protection &&
             !(restored_choice_ && !persistence_.bodyDirty())) {
    auto old=persistence_.recoveryCopy(current_id_,SaveLane::Protection);
    if (!success(old.status) && old.status!=Status::NotFound && old.status!=Status::Corrupt)
      return {old.status,"protect_read"};
    if (old.snapshot.generation!=token->protection_generation ||
        old.snapshot.text_crc32!=token->protection_crc ||
        (old.snapshot.generation && !token->replace_protection))
      return {Status::StaleToken,"protect_changed"};
    const auto saved=persistence_.saveView(current_id_,SaveLane::Protection,current);
    if (saved!=Status::Ok) return {saved,"protect"};
  }
  // Keep the selected snapshot. AUTO can advance the body counter while
  // confirmation is open, including when Enter is queued behind the writer.
  const auto latest_body_generation = std::max(token->latest_body_generation,
      persistence_.knownBodyGeneration(current_id_, session_serial_, token->mount_epoch));
  const std::uint64_t body_generation = token->target.generation;
  const std::uint32_t body_crc32 = token->target.text_crc32;
  const bool body_lane_identity =
      token->target_source == RestoreSource::Auto ||
      token->target_source == RestoreSource::Manual;
  // F7 FIX1: startup overlays POSITION on the latest body. Check it without
  // applying it to the chosen snapshot. Older bodies still need a body save.
  PositionRecord position{};
  // A tied manual point needs a newer body unless the verified reopen
  // body is identical. POSITION can repair the view, never the text.
  const bool shadowed = token->manual_auto_tie && token->target_source == RestoreSource::Manual;
  const bool pending_view = body_lane_identity && !shadowed &&
      body_generation >= reopen &&
      (persistence_.readPosition(current_id_, token->target, position) != Status::Ok ||
       !StoredView(token->target).matches(position));
  if (token->editor_revision != editor_.revision() || token->session_serial != session_serial_ ||
      token->mount_epoch != catalog_.boundSession().mount_epoch || catalog_.validateSession() != Status::Ok)
    return {Status::StaleToken, "restore_recheck"};
  const Status installed = editor_.install(&token->target); if (installed != Status::Ok) return {Status::InstallFailed, "editor_install", true, false};
  ++session_serial_;
  persistence_.bindCurrent(
      current_id_, session_serial_, body_lane_identity ? body_generation : 0U,
      body_lane_identity ? body_crc32 : 0U, editor_.bodyRevision(),
      latest_body_generation,
      body_lane_identity ? token->target_source : RestoreSource::None,
      true, shadowed, reopen, token->previous);
  conflict_ = body_lane_identity && token->manual_auto_tie;
  manual_preview_ = conflict_ && shadowed;
  difference_ = token->divergence_byte;
  restored_choice_ = !conflict_ && token->command == RestoreCommand::Manual &&
                     body_generation < reopen;
  discard_ = false;
  token->valid = false;
  if (pending_view) persistence_.requirePositionWrite(now_ms);
  if (!body_lane_identity) {
    persistence_.onBodyMutation(now_ms, editor_.bodyRevision());
  }
  return {Status::Ok, "complete", true, false};
}

void DocumentSession::onBodyMutation(const std::uint32_t now_ms) noexcept {
  restored_choice_ = discard_ = false;
  persistence_.onBodyMutation(now_ms, editor_.bodyRevision());
}

SessionState DocumentSession::state() const noexcept {
  SessionState value{};
  value.has_current = hasCurrent();
  value.current_id = current_id_;
  value.body_dirty = persistence_.bodyDirty();
  value.position_recorded = !persistence_.positionDirty();
  value.medium_available = catalog_.validateSession() == Status::Ok;
  value.busy = busy_;
  value.background_save_active = persistence_.backgroundSaveActive();
  value.session_serial = session_serial_;
  return value;
}

Status DocumentSession::acquireExternalCreate() noexcept {
  if(busy_||persistence_.backgroundSaveActive())return Status::Busy;
  if(editor_.compositionActive())return Status::CompositionActive;
  if(editor_.inputQueuePending())return Status::Busy;
  external_create_=true;busy_=true;return Status::Ok;
}
void DocumentSession::releaseExternalCreate() noexcept {
  if(external_create_){external_create_=false;busy_=false;}
}

}  // namespace hanime::documents
