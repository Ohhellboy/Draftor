// Modified 2026-12-25: independent saving after the Waveshare ON inheritance gate.
#include "device_ime.hpp"
#if DRAFTOR_INHERIT_R1
#include "learning_inheritance.hpp"
#endif

namespace ime_device {
#if BGIME_A_REV1_DAILY
void DeviceIme::dailyFeedback(const char* message){
 feedback_=message;feedback_until_=clockUs()+1400000ULL;app_.dirtyDisplay=true;
}
void DeviceIme::dailyFault(){
 if(learning_)learning_->configure(learning_->lambda(),false,false);
 daily_phase_=DailyLearningPhase::Fault;daily_detach_=true;app_.dirtyDisplay=true;
}
bool DeviceIme::dailyOpen(){
 retireLearningConsumers();
 if(!learning_||!learning_->open(!DRAFTOR_INHERIT_R1)){dailyFault();return false;}
 daily_phase_=DailyLearningPhase::Opening;app_.dirtyDisplay=true;return true;
}
bool DeviceIme::dailyKey(const s3hid::Event& e){
 if(daily_phase_==DailyLearningPhase::Disabled)return false;
 const bool toggle=e.usage==63&&(e.mods==1||e.mods==16||e.mods==17);
 const bool primary=((e.mods&0x11)!=0)!=((e.mods&0x88)!=0);
 const bool save=(e.usage==63&&!e.mods)||(e.usage==22&&primary&&!(e.mods&0x66));
 if(!toggle&&!save)return false;
 // Already admitted by fresh(). Consume a refused chord here, too.
 if(save&&!app_.session.hasCurrent()&&app_.session.currentPending()&&!app_.commandBarrier()){
  (void)app_.requestSave(e.ms);return true;
 }
 if(active()||reset_active_||app_.leaveQuestion()||app_.commandBarrier()||app_.transferActive()||
    !app_.session.hasCurrent()||app_.filesOpen()||app_.findOpen()||app_.renameOpen()||
    app_.statsOpen()||app_.menuHelpOpen()||app_.manager.state().pending!=s3app::ds::PendingAction::None){
  dailyFeedback("请先完成当前操作");return true;
 }
 if(save){
  feedback_until_=0;app_.dirtyDisplay=true;
  if(learning_&&(daily_phase_==DailyLearningPhase::Enabled||daily_phase_==DailyLearningPhase::Paused))
   learning_->retryWrite();
  if(app_.manualSaveNeeded())(void)app_.requestSave(e.ms);
  return true;
 }
#if DRAFTOR_INHERIT_R1
 // A rejected toggle cannot start a writer, suppress the gate or fall through.
 if(blocked_history_||daily_phase_==DailyLearningPhase::Opening)return true;
#endif
 if((daily_phase_!=DailyLearningPhase::Enabled&&daily_phase_!=DailyLearningPhase::Paused)||
    !learning_||!learning_->ready()||learning_->resetBusy()
#if BGIME_L2_R1_TEST_ONLY
    ||words_.pending()||page_.open()
#endif
   ){dailyFeedback("请稍后再试");return true;}
 // The single loop owner retires only the old ranking/commit consumers.
 // Accepted tickets, resets, the file owner and both writers stay live.
 const bool enable=daily_phase_==DailyLearningPhase::Paused;
 retireLearningConsumers();
 if(!learning_->configure(learning_->lambda(),enable,enable)){dailyFault();return true;}
 daily_phase_=enable?DailyLearningPhase::Enabled:DailyLearningPhase::Paused;
 dailyFeedback(enable?"学习已开启":"学习已暂停");return true;
}
#endif
bool DeviceIme::startDailyLearning(bool root_ready){
#if BGIME_A_REV1_DAILY
 if(daily_phase_!=DailyLearningPhase::Disabled||active())return false;
#if DRAFTOR_INHERIT_R1
 if(!root_ready||!learning_){blocked_history_=true;dailyFault();return false;}
 try{inheritance_.reset(new LearningInheritance(resources_));}
 catch(const std::bad_alloc&){blocked_history_=true;dailyFault();return false;}
 daily_phase_=DailyLearningPhase::Opening;app_.dirtyDisplay=true;return true;
#else
#if BGIME_L2_R1_TEST_ONLY
 words_.start(resources_);
#endif
 if(!root_ready||!learning_){dailyFault();return false;}
 return dailyOpen();
#endif
#else
 (void)root_ready;return false;
#endif
}
#if DRAFTOR_INHERIT_R1
void DeviceIme::inheritStep(){
 using Result=LearningInheritance::Result;
 Result result=Result::Blocked;
 try{result=inheritance_->step();}
 catch(const std::bad_alloc&){}
 if(result==Result::Pending)return;
 counts_only_=result==Result::CountsOnly;
 cleanup_history_=inheritance_->needsCleanup();
 inheritance_.reset();
 // No consumer existed yet. Preserve raw input buffered during initialization.
 if(result==Result::Blocked||!learning_->open(result==Result::Fresh)){
  blocked_history_=true;dailyFault();
 }
}
#endif
void DeviceIme::serviceDailyLearning(){
#if BGIME_A_REV1_DAILY
 if(daily_phase_==DailyLearningPhase::Disabled)return;
#if DRAFTOR_INHERIT_R1
 if(inheritance_)return;
 if(daily_phase_==DailyLearningPhase::Opening&&learning_&&learning_->phase()==LearningPhase::Error)blocked_history_=true;
#endif
 if(learning_&&learning_->phase()==LearningPhase::Error&&daily_phase_!=DailyLearningPhase::Fault)dailyFault();
 if(daily_phase_==DailyLearningPhase::Fault){
  if(daily_detach_&&!active()){retireLearningConsumers();daily_detach_=false;}
 }else if(daily_phase_==DailyLearningPhase::Opening&&learning_->ready()){
#if DRAFTOR_INHERIT_R1
  if(cleanup_history_){
   cleanup_history_=false;
   try{LearningInheritance::finish(resources_);}catch(const std::bad_alloc&){}
  }
  words_.start(resources_);
#endif
  if(!learning_->configure(learning_->lambda(),true,true))dailyFault();
  else {daily_phase_=DailyLearningPhase::Enabled;app_.dirtyDisplay=true;}
 }
#if DRAFTOR_INHERIT_R1
 if(counts_only_&&daily_phase_==DailyLearningPhase::Enabled&&!words_.pending()){
  counts_only_=false;dailyFeedback("已继承计数，未用旧索引");
 }
#endif
 if(feedback_until_&&clockUs()>=feedback_until_){feedback_until_=0;app_.dirtyDisplay=true;}
 const auto now=dailySaveState();
 if(now!=last_save_state_){last_save_state_=now;app_.dirtyDisplay=true;}
#endif
}
DailyLearningPhase DeviceIme::dailyLearningPhase()const{
#if BGIME_A_REV1_DAILY
 return daily_phase_;
#else
 return DailyLearningPhase::Disabled;
#endif
}
DailySaveState DeviceIme::dailySaveState()const{
 using S=DailySaveState;
#if BGIME_A_REV1_DAILY
 if(daily_phase_==DailyLearningPhase::Disabled)return S::Inactive;
 // Session binding and the two independent dirty revisions are maintained
 // by the document owner. Never latch success from an old operationSerial.
 const auto d=app_.session.state();
 const bool bodyBusy=d.background_save_active||app_.manualSavePending();
 const bool bodyFailed=!d.medium_available||(!bodyBusy&&(app_.session.currentPending()||app_.documentWriteFailed()));
#if DRAFTOR_INHERIT_R1
 if(blocked_history_)return bodyFailed?S::HistoryAndBodyError:S::HistoryBlocked;
 if(daily_phase_==DailyLearningPhase::Opening)return bodyFailed?S::DocumentError:S::CheckingHistory;
#endif
 bool unsafe=app_.session.conflict()||app_.session.leaveDecision()||app_.leaveQuestion()||active()||d.busy||!d.has_current||!app_.ready()||app_.commandBarrier()||
             app_.transferActive()||app_.bodyNavigationPending()||app_.renameOpen()||
             app_.manager.state().pending!=s3app::ds::PendingAction::None;
 const bool dirty=app_.document.dirty()||d.body_dirty||!d.position_recorded||app_.persistence.olderThanLatest();
 auto learning=(!learning_||daily_phase_==DailyLearningPhase::Fault)?LearningStorage::Failed:learning_->storageState();
#if BGIME_L2_R1_TEST_ONLY
 unsafe=unsafe||page_.open();
 if(words_.uncertain()&&!words_.recovering())return bodyFailed?S::BothError:S::WordsError;
 if(words_.pending()&&learning==LearningStorage::Confirmed)learning=LearningStorage::Pending;
#endif
 if(bodyFailed)return learning==LearningStorage::Failed?S::BothError:S::DocumentError;
 if(learning==LearningStorage::Failed)
  return !bodyBusy&&!unsafe&&!dirty?S::OnlyBodySaved:S::LearningError;
 if(app_.manualSaveWaiting())return S::Waiting;
 if(bodyBusy)return S::Writing;
 if(unsafe||dirty)return S::Unsaved;
 if(reset_active_||learning!=LearningStorage::Confirmed)return S::Writing;
 return S::Saved;
#else
 return S::Inactive;
#endif
}
bool DeviceIme::dailySafeToPowerOff()const{return dailySaveState()==DailySaveState::Saved;}
const char* DeviceIme::dailyLearningNotice()const{
#if BGIME_A_REV1_DAILY
#if DRAFTOR_INHERIT_R1
 if(blocked_history_)return "学习未继承，原记录保留";
 if(daily_phase_==DailyLearningPhase::Opening)return "检查学习记录";
#endif
 if(feedback_until_)return feedback_;
#if BGIME_L2_R1_TEST_ONLY
 if(word_notice_until_&&!active())return words_.message();
#endif
 if(daily_phase_==DailyLearningPhase::Opening)return "正在开启学习";
#endif
 return "";
}
}
