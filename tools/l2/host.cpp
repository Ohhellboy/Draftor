// SPDX-License-Identifier: Apache-2.0
// Product integration replay. The only files under test belong to the scratch card.
#include "device_ime.hpp"
#include "execution_budget.hpp"
#include "chinese_font.hpp"
#include "hanime_document_sd_storage.hpp"
#include "product_input.hpp"
#include "ime_presentation.hpp"
#include "ime_presentation_policy.hpp"
#include "hanime/score_policy.hpp"
#include "hanime/verified_resource.hpp"
#include "hanime/base_order.hpp"
#include <filesystem>
#include <iostream>
#include <algorithm>
#include <map>
#include <set>
#include <stdexcept>

namespace fs=std::filesystem;
using namespace ime_device;
using namespace hanime;
using std::cout;
using std::string;
using Rule=hanime_extension::SchemeRules;
#define CHECK(v) do {if(!(v))throw std::runtime_error(string("line ")+std::to_string(__LINE__)+" " #v);}while(0)

StableLexemeKey id(string word) {
  auto desc=R"({"canonical_form_namespace":"zh-Hans","canonical_surface":")"+word+
    R"(","identity_model":"HANIME_ORTHOGRAPHIC_COMMIT_ENTRY_V1","normalization":"NFC"})";
  return {sha256(desc.data(),desc.size())};
}
struct Rig {
  s3fs::Fs files;
  hanime::documents::ArduinoSdStoragePort storage;
  ChineseFont font;
  s3app::App app;
  Resources resources;
  LearningTrial learning;
  DeviceIme ime;
  s3app::ProductInput product;
  uint32_t now=0,frame=0;
  uint64_t turns=0;
  Rig():files(L2_HOST_ROOT "/TEST_DOCS"),storage(files),app(storage,{},7611,font),
    resources(RESOURCE_ROOT),learning(string(r2::StateRoot)+"/a.hns",string(r2::StateRoot)+"/b.hns",resources.mount()),
    ime(app,resources,font,nullptr,{},&learning) {
    CHECK(font.start(L2_HOST_ROOT "/HANIME/IME/R1_API080/matched28.hbf1",resources.mount()));
    while(!font.ready()){font.service();CHECK(!font.failed());}
    storage.noteMounted();CHECK(app.startup(++now));
    CHECK(ime.startDailyLearning(true));drain();
    CHECK(ime.dailyLearningPhase()==DailyLearningPhase::Enabled);
    cout<<"boot gen="<<ime.words().generation()<<" resident="<<ime.words().resident()
        <<" peak_external="<<ime.words().peak()<<" result="<<ime.words().message()
        <<" body_bytes="<<app.document.text().size()<<" learning=ON seq="<<learning.fileInfo().sequence<<"\n";
    tap(57);drain();CHECK(ime.chinese());CHECK(ime.composition());
  }
  void turn() {
    ++turns;app.service(++now,false);learning.service(ime.active());
    RankingExecutionWindow window(clockUs()+1000);
    for(unsigned n=0;n<128;++n){
      ime.service(false);
      CHECK(resources.state()!=ResourceState::Error);
      CHECK(learning.phase()!=LearningPhase::Error);
      if(!ime.hasWork()||candidateWorkShouldYield(&ime,&app))break;
    }
    if(candidatePublicationPending(&ime,&app))frame=publishVisibleCandidate(&ime,&app);
  }
  void drain(){
    auto begin=turns;
    do{turn(); CHECK(turns-begin<100000);}
    while(ime.hasWork()||app.persistence.backgroundSaveActive()||app.manualSavePending()||
          ime.dailyLearningPhase()==DailyLearningPhase::Opening);
    frame=ime.framePresented();
  }
  s3hid::Event event(uint8_t key,bool down=true,uint8_t mods=0){
    s3hid::Event e{1,++now,key,mods,down,0,frame,ime.attemptSerial()};
    e.received_us=clockUs();e.ime_context=ime.ingressContext();e.resource_owner=ime.resourceOwner();
    return e;
  }
  void send(s3hid::Event e){
    if(!product.layout(app,e)&&!product.ime(app,&ime,e))app.key(e,ime.chinese());
  }
  void tap(uint8_t key,uint8_t mods=0){for(bool down:{true,false})send(event(key,down,mods));}
  void scheme(Rule r) {
    for(int i=0;i<3&&resources.rules()!=r;++i){tap(44,1);drain();}
    CHECK(resources.rules()==r);
  }
  void query(string code,bool whole=true){
    for(char c:code){tap(c-'a'+4);drain();}
    CHECK(ime.raw()==code);
    if(whole){
      if(!ime.view()->count)cout<<"empty "<<code<<" state="<<int(ime.window()->state())<<"\n";
      CHECK(ime.view()->count);
      CHECK(ime.composition()->page().begin==0&&ime.composition()->page().end==code.size());
    }
  }
  void cancel(){for(unsigned i=0;i<3&&ime.active();++i){tap(41);drain();}CHECK(!ime.active());}
  void row(size_t n){ime.window()->request(n,0,true);drain();CHECK(ime.view()->row==n);}
  const CandidateRow& visible() {
    auto& v=*ime.view();CHECK(v.count&&v.row>=v.rows[0].index&&v.row-v.rows[0].index<v.count);
    return v.rows[v.row-v.rows[0].index];
  }
  int column(string word) {
    auto& r=visible();for(size_t c=0;c<r.count;++c)
      if(string(r.items[c].text.data(),r.items[c].bytes)==word)return int(c);
    return -1;
  }
  uint32_t count(StableLexemeKey key){
    auto* owner=learning.counts();CHECK(owner);
    auto t=owner->begin_count(owner->view(),key);
    for(unsigned i=0;i<20000;++i){
      auto r=owner->advance_count(t,{1,256,32});
      if(r.status==CountStatus::Found||r.status==CountStatus::NotFound){owner->cancel_count(t);return r.count;}
      CHECK(r.status==CountStatus::Pending);
    }
    throw std::runtime_error("count bound");
  }
  void choose(string word,int votes) {
    string body(app.document.text());
    int c=column(word);CHECK(c>=0);
    auto item=visible().items[c];
    CHECK(item.key==id(word));CHECK(item.end==ime.raw().size());
    tap(30+c);drain();if(ime.active()){tap(40);drain();}
    CHECK(ime.receipt().status==CompositionStatus::Accepted);
    CHECK(string(app.document.text())==body+word);
    auto t=ime.receipt().learning_ticket();
    cout<<word<<" rank="<<item.ordinal+1<<" Accepted bytes="<<app.document.text().size()
        <<" receipt="<<t.receipt().members;
    if(learning.ready())cout<<" memory="<<count(item.key);
    cout<<"\n";
    CHECK(t.receipt().members==size_t(votes));
    if(votes)CHECK(t.member(0).key==item.key&&t.member(0).runtime_ref==(item.ref>242979?0:item.ref));
  }
  void reset(string word) {
    int c=column(word);CHECK(c>=0);
    auto pos=ime.view()->row;string before(app.document.text());
    tap(30+c,1);drain();CHECK(ime.view()->row==pos);CHECK(string(app.document.text())==before);
    CHECK(count(id(word))==0);cout<<word<<" reset Count=0 row="<<pos<<"\n";cancel();
  }
  void save(){
    const bool enabled=learning.recording();
    tap(63);drain();
    CHECK(ime.dailySafeToPowerOff()&&learning.recording()==enabled&&learning.applying()==enabled);
  }
  void toggle(){
    bool enabled=learning.recording();
    const bool dirty=app.document.dirty(),manual=app.manualSavePending();
    const auto serial=app.operationSerial;
    tap(63,1);
    CHECK(app.document.dirty()==dirty&&app.manualSavePending()==manual&&app.operationSerial==serial);
    drain();
    CHECK(ime.dailyLearningPhase()==(enabled?DailyLearningPhase::Paused:DailyLearningPhase::Enabled));
    CHECK(learning.ready()&&learning.recording()!=enabled&&learning.applying()!=enabled);
    cout<<(enabled?"paused":"resumed")<<" state_writes="<<learning.files().io.writes
        <<" write_bytes="<<learning.files().io.write_bytes<<" syncs="<<learning.files().io.syncs<<"\n";
  }
  void deer(uint32_t n,bool full,bool select) {
    scheme(full?Rule::FullPinyin:Rule::R1Xiaohe);
    const string code=full?"luyou":"luyz";query(code);
    int c=column("鹿邮");cout<<code<<" column="<<c+1<<" width="<<visible().width<<"\n";
    CHECK(c==int(n<2?2:n==2?1:0));CHECK(visible().count==3);
    if(learning.applying())CHECK(count(id("鹿邮"))==n);
    if(select)choose("鹿邮",learning.recording()&&c!=0);else cancel();
  }
};

void lengths(Rig& r) {
  r.deer(0,false,false);r.deer(0,true,false);
  for(auto rule:{Rule::FullPinyin,Rule::R1Xiaohe}) {
    r.scheme(rule);
    if(rule==Rule::R1Xiaohe) {r.tap(61);r.drain();}
    for(int n:{5,8}){
      auto word=n==5?"鹿邮编辑部":"鹿邮编辑部测试组";
      auto code=rule==Rule::FullPinyin?(n==5?"luyoubianjibu":"luyoubianjibuceshizu"):
        (n==5?"luyzbmjibu":"luyzbmjibuceuizu");
      r.query(code);CHECK(r.column(word)==0&&r.visible().count==1);
      cout<<"whole="<<code<<" vertical="<<r.visible().vertical<<" extent="<<r.visible().width<<" ";
      CHECK(r.visible().width<=(r.visible().vertical?356:284));r.choose(word,0);
      CHECK(r.count(id(word))==0);
    }
  }
  r.save();
}
void alias(Rig& r){
  auto key=id("路由");
  r.scheme(Rule::FullPinyin);
  r.query("luren");int c=r.column("路由");
  cout<<"additional mapping column="<<c+1<<"\n";
  CHECK(c>0&&r.visible().items[c].ref==196721);
  r.choose("路由",1);CHECK(r.count(key)==1);
  CHECK(r.learning.personal()->healthy()&&r.learning.personal()->cost().refs==1);
  for(auto rule:{Rule::R1Xiaohe,Rule::FullPinyin,Rule::DirectExact}) {
    r.scheme(rule);
    auto code=rule==Rule::FullPinyin?"luyou":rule==Rule::R1Xiaohe?"luyz":"khmh";
    r.query(code);
    auto pos=r.column("路由");CHECK(pos>=0&&r.visible().items[pos].ref==196721);
    CHECK(r.count(key)==1);
    if(rule!=Rule::DirectExact)CHECK(r.visible().count==3);
    cout<<"formal "<<code<<" ref=196721 shared=1\n";
    if(rule==Rule::DirectExact)r.reset("路由");else r.cancel();
  }
  r.scheme(Rule::FullPinyin);r.query("luren");CHECK(r.column("路由")>0&&r.count(key)==0);
  r.cancel();r.save();
}
void scopes(Rig& r) {
  r.query("luyz");auto old=r.visible().items[2];
  const auto body=string(r.app.document.text());
  auto stale=r.event(32);auto staleReset=r.event(32,true,1);
  auto initial=r.count(old.key);
  // Focus changes on an application route, independently of the raw owner.
  r.app.key(r.event(9,true,1),true);r.drain();CHECK(r.app.findOpen());
  CHECK(!r.ime.active());CHECK(r.ime.composition()->select(old.selection)!=hanime_extension::Status::Working);
  r.send(stale);r.send(r.event(32,false));r.send(staleReset);r.send(r.event(32,false,1));r.drain();
  r.query("luyz");CHECK(r.column("鹿邮")==-1&&r.visible().count==2);
  r.cancel();r.app.key(r.event(9,true,1),true);r.drain();CHECK(!r.app.findOpen());
  r.app.key(r.event(59),true);r.drain();CHECK(r.app.filesOpen());
  r.app.key(r.event(21),true);r.drain();CHECK(r.app.renameOpen());
  r.query("luyz");CHECK(r.column("鹿邮")==-1&&r.visible().count==2);
  r.cancel();r.app.key(r.event(41),true);r.app.key(r.event(41),true);r.drain();
  CHECK(!r.app.renameOpen()&&!r.app.filesOpen());
  CHECK(body==string(r.app.document.text())&&r.count(old.key)==initial);
  r.query("luyz");CHECK(r.column("鹿邮")>=0);r.cancel();
  cout<<"Find/Rename system only, stale frame and reset rejected, body unchanged\n";
}


struct RangeReader {
  Rig& r;
  RankItem work[7],out[7];
  ExactRanker rank;
  RankTicket ticket;
  RankBoundary first,last;
  std::vector<RankItem> page;
  bool more=false;
  RangeReader(Rig& rig,string code,bool noExtras=false):r(rig),
    rank(r.resources.scheme,r.resources.shared,*r.learning.counts(),work,7,8,64,0,true,
         r.learning.personal(),noExtras?nullptr:r.ime.words().view()){
    CHECK(rank.begin_input(code,r.resources.mount()->epoch,{ARev1PolicyRevision,0})==RankStatus::InProgress);
  }
  void fetch(RangeDirection dir,bool overlap=false){
    auto anchor=dir==RangeDirection::Before?&first:dir==RangeDirection::After?&last:nullptr;
    CHECK(rank.request_range(dir,anchor,7,out,7,&ticket)==RankStatus::InProgress);
    RankStatus status;
    unsigned step=0;
    do{
      if(overlap&&r.learning.hasWork())r.learning.service(true);
      auto s=rank.advance(ticket,Resources::Budget);status=s.status;
      CHECK(s.cost.read_calls<=1&&s.cost.read_bytes<=1024&&s.cost.work_items<=1024);
      CHECK(++step<2000000);
    }while(status==RankStatus::InProgress||status==RankStatus::WaitingState);
    CHECK(status==RankStatus::Ready);
    auto v=rank.result(ticket);
    CHECK(v.size&&v.size<=7);more=v.has_more;
    page.assign(v.items,v.items+v.size);
    first=rank.boundary(ticket,0);last=rank.boundary(ticket,v.size-1);
    rank.release(ticket);
  }
};
void report(Rig& r,RangeReader& reader,string name,IoCounters io,LearningIo data,r1::IndexCost start,
            draftor::memory::AllocationStats allocations){
  auto s=reader.rank.statistics();auto m=reader.rank.memory_usage();
  auto rd=metrics.io()-io;auto f=r.learning.files().io;auto idx=r.learning.personal()->cost();
  auto mem=draftor::memory::allocation_stats;
  cout<<name<<" ranges="<<s.range_requests<<" work="<<s.work_items<<" groups="<<s.candidate_groups
      <<" Count="<<s.count_lookups<<" cached="<<s.cached_ranges<<" factsIO="<<s.read_calls<<"/"<<s.read_bytes
      <<" tf="<<rd.reads<<"/"<<rd.bytes<<" stateR="<<f.reads-data.reads<<"/"<<f.read_bytes-data.read_bytes
      <<" stateW="<<f.writes-data.writes<<"/"<<f.write_bytes-data.write_bytes
      <<" indexR="<<idx.reads-start.reads<<"/"<<idx.read_bytes-start.read_bytes
      <<" indexW="<<idx.writes-start.writes<<"/"<<idx.write_bytes-start.write_bytes
      <<" external="<<mem.calls-allocations.calls<<"/"<<mem.requested_bytes-allocations.requested_bytes
      <<" impl="<<m.impl_bytes<<" replay="<<m.replay_allocated_bytes<<"\n";
}
void measure(Rig& r,string code,bool all,bool overlap=false){
  r.scheme(Rule::FullPinyin);
  CHECK(r.learning.personal()&&r.learning.personal()->healthy());
  auto io=metrics.io();auto data=r.learning.files().io;auto idx=r.learning.personal()->cost();
  auto allocations=draftor::memory::allocation_stats;
  RangeReader reader(r,code);
  reader.fetch(RangeDirection::First,overlap);
  report(r,reader,code+" first",io,data,idx,allocations);
  std::vector<RankItem> seen=reader.page;
  if(!all){
    if(reader.more){
      reader.fetch(RangeDirection::After,overlap);
      reader.fetch(RangeDirection::Before,overlap);
      CHECK(reader.page.size()==seen.size());
      for(size_t j=0;j<seen.size();++j)CHECK(reader.page[j].key==seen[j].key);
      report(r,reader,code+" three",io,data,idx,allocations);
    }
    return;
  }
  while(reader.more){
    reader.fetch(RangeDirection::After);
    seen.insert(seen.end(),reader.page.begin(),reader.page.end());
    CHECK(seen.size()<=1024);
  }
  auto start=seen.size()-reader.page.size();
  size_t reverse=0;
  while(start){
    reader.fetch(RangeDirection::Before);CHECK(reader.page.size()==std::min<size_t>(7,start));
    start-=reader.page.size();
    for(size_t j=0;j<reader.page.size();++j){
      CHECK(seen[start+j].key==reader.page[j].key&&seen[start+j].score==reader.page[j].score);
    }
    CHECK(reader.more==(start!=0));++reverse;
  }
  std::set<StableLexemeKey> keys;
  cout<<"ordering "<<code<<" total="<<seen.size()<<" reverse="<<reverse<<"\n";
  for(auto& item:seen){
    CHECK(keys.insert(item.key).second);
    cout<<"ITEM "<<format_slk1(item.key)<<" "<<item.score<<" "<<item.ref<<" "<<item.effective_count<<"\n";
  }
  report(r,reader,code+" all",io,data,idx,allocations);
}


void faults(string which) {
  Resources resources(RESOURCE_ROOT);
  ChineseFont font;
  CHECK(font.start(L2_HOST_ROOT "/HANIME/IME/R1_API080/matched28.hbf1",resources.mount()));
  while(!font.ready()){font.service();CHECK(!font.failed());}
  ColdWords loader;loader.start(resources);
  unsigned n=0;
  while(loader.pending()&&!resources.ready()){resources.service();CHECK(++n<500000);}
  // Arm only after the read-only two-slot inspection, before the seal.
  using F=r2::FaultOp;
  if(which=="short")r2::fault={F::Write};
  if(which=="sync")r2::fault={F::Sync};
  if(which=="close")r2::fault={F::Close,1};
  if(which=="readback")r2::fault={F::Read,1};
  if(which=="open")r2::fault={F::Open,1};
  if(which=="oom")draftor::memory::allocation_fail_after=0;
  while(loader.pending()){loader.step(resources,font);CHECK(++n<501000);}
  draftor::memory::allocation_fail_after=-1;
  cout<<"loader gen="<<loader.generation()<<" message="<<loader.message()
      <<" uncertain="<<loader.uncertain()<<" injected="<<r2::fault.fired
      <<" peak_external="<<loader.peak()<<"\n";
  if(which=="oom")CHECK(!loader.generation());
  else if(which!="none")CHECK(loader.uncertain()&&r2::fault.fired);
}
struct Sink final:TextCommitSink {
  int disposition=0,called=0;
  string body;
  bool commit(std::string_view s)override {
    ++called;if(disposition==1)return false;if(disposition==2)throw 99;
    body+=s;return true;
  }
};
void actionTests(Rig& r) {
  auto* users=r.ime.words().view();CHECK(users);
  const auto k=id("鹿邮");
  auto raw=r.resources.shared.activation_handle();
  auto batch=users->lookup("xiaohe","luyz");CHECK(batch.size);
  auto ref=batch.rows[0].ref;CHECK(ref>242979);
  auto cfg=compositionConfig(Rule::R1Xiaohe);r.learning.configure(cfg,&r.resources);cfg.users=users;
  auto cc=submissionConfig(cfg);cc.users=users;cc.learning=CompositionLearningPolicy::Record;
  using C=hanime_extension::Composition;
  using St=hanime_extension::Status;
  using CS=CompositionStatus;
  auto select=[&](C& c,CandidateWindow& window,bool automatic=false){
    for(int n=0;window.busy();++n){window.service();CHECK(n<200000);}
    auto& v=window.view();CHECK(v.count&&v.rows[0].count==3);
    if(automatic) {
      CHECK(c.select(c.selection(2))==St::Working);
      auto op=c.operation();while(c.tick(op,Resources::Budget).status==St::Working){}
    }else{
      window.framePresented();
      CHECK(window.choose(2,v.generation)==ChoiceResult::Captured);
      for(int n=0;window.busy();++n){window.service();CHECK(n<200000);}
    }
    auto snap=c.snapshot();CHECK(snap.member_count>0);
    auto m=snap.members[snap.member_count-1];CHECK(m.key==k&&m.ref==ref);
    CHECK(m.learning_source.eligible(ref)!=automatic);
    return m;
  };
  C c(r.resources.scheme,r.resources.shared,Rule::R1Xiaohe,cfg);
  CandidateWindow window(c,r.font);
  CHECK(c.edit_raw(0,0,"luyzluyz")==St::Ready);
  window.query(4);auto a=select(c,window);
  window.query(8);auto b=select(c,window);
  CHECK(!a.learning_source.same_action(b.learning_source));
  CHECK(c.snapshot().selected_text=="鹿邮鹿邮");
  CHECK(c.retract_last()==St::Ready&&c.snapshot().member_count==1);
  window.query(8);auto autoMember=select(c,window,true);
  CHECK(!autoMember.learning_source.eligible(ref));
  CHECK(c.reopen_segment(1)==St::Ready);
  window.query(8);auto fresh=select(c,window);
  CHECK(!fresh.learning_source.same_action(b.learning_source));
  CHECK(c.revalidate()==St::Working);
  auto op=c.operation();St result;
  do{result=c.tick(op,Resources::Budget).status;}while(result==St::Working);
  CHECK(result==St::Ready&&c.snapshot().selected_text=="鹿邮鹿邮");
  auto initial=r.count(k);
  for(int behavior:{1,2,0}){
    Sink sink;sink.disposition=behavior;
    CompositionCommitter comm(r.resources.shared,sink,cc,r.learning.counts());
    CompositionMember pair[]={{ref,k,{0,4},{},a.learning_source},{ref,k,{4,8},{},fresh.learning_source}};
    auto prepared=comm.prepare(raw,{1,1,{0,8}},pair,2);
    auto h=prepared.transaction;
    for(unsigned n=0;h.result().status==CS::Preparing;++n){comm.advance(h,Resources::Budget);CHECK(n<10000);}
    CHECK(h.result().status==CS::Ready);
    auto state=comm.confirm(h).status;
    CHECK(state==(behavior==0?CS::Accepted:behavior==1?CS::RetryableNoEffect:CS::UnknownOutcome));
    CHECK(comm.confirm(h).status==state&&sink.called==1);
    if(behavior==0){
      CHECK(sink.body=="鹿邮鹿邮"&&h.learning_ticket().receipt().members==2);
      r.drain();CHECK(r.count(k)==initial+2);
    }else CHECK(r.count(k)==initial);
  }
  Sink sink;
  CompositionCommitter comm(r.resources.shared,sink,cc,r.learning.counts());
  CompositionMember pair[]={{ref,k,{0,4},{},a.learning_source},{ref,k,{4,8},{},a.learning_source}};
  auto h=comm.prepare(raw,{2,2,{0,8}},pair,2).transaction;
  while(h.result().status==CS::Preparing)comm.advance(h,Resources::Budget);
  CHECK(comm.confirm(h).status==CS::Accepted);
  CHECK(h.learning_ticket().receipt().members==1);
  r.drain();CHECK(r.count(k)==initial+3);
  cout<<"recheck + retract + replace, automatic public select ineligible, refused/unknown no replay, two actions +2, duplicate +1\n";
}
void stale(Rig& r){
  using CS=CompositionStatus;
  r.query("luyz");
  const auto item=r.visible().items[r.column("鹿邮")];
  auto reset=r.event(30+r.column("鹿邮"),true,1);
  auto selection=r.event(30+r.column("鹿邮"));
  auto before=r.count(item.key);auto body=string(r.app.document.text());
  RangeReader reader(r,"luyz");reader.fetch(RangeDirection::First);
  CHECK(reader.rank.boundary_is_current(reader.first));
  auto* users=r.ime.words().view();CHECK(users);
  CompositionConfig config;config.users=users;
  Sink sink;CompositionCommitter comm(r.resources.shared,sink,config);
  auto binding=r.resources.shared.activation_handle();
  CompositionMember m{item.ref,item.key,{0,4},{},{}};
  m.output.form="product-default-traditional";
  auto h=comm.prepare(binding,{1,1,{0,4}},&m,1).transaction;
  while(h.result().status==CS::Preparing)comm.advance(h,Resources::Budget);
  CHECK(h.result().status==CS::OutputRestricted);
  for(auto mode:{OutputInvocation::Profile,OutputInvocation::Explicit,OutputInvocation::Expanded}){
    m.output={"source-preserve",mode};
    h=comm.prepare(binding,{1,1,{0,4}},&m,1).transaction;
    while(h.result().status==CS::Preparing)comm.advance(h,Resources::Budget);
    CHECK(h.result().status==CS::Ready&&h.result().output==OutputStatus::Exact);
    CHECK(comm.prepared(h,[](auto& view){CHECK(view.text=="鹿邮");})==CS::Ready);
  }
  m.output={};
  m.expected_key=id("陆邮");
  CHECK(comm.prepare(binding,{1,1,{0,4}},&m,1).status==CS::InvalidRequest);
  m.expected_key=item.key;h=comm.prepare(binding,{2,2,{0,4}},&m,1).transaction;
  while(h.result().status==CS::Preparing)comm.advance(h,Resources::Budget);
  CHECK(h.result().status==CS::Ready);
  const_cast<ColdWords&>(r.ime.words()).retire();
  CHECK(!reader.rank.boundary_is_current(reader.first));
  CHECK(comm.confirm(h).status==CS::Stale&&!sink.called);
  CHECK(r.ime.composition()->select(item.selection)==hanime_extension::Status::Stale);
  r.send(reset);r.send(r.event(reset.usage,false,1));r.send(selection);r.send(r.event(selection.usage,false));
  CHECK(!r.learning.resetBusy());CHECK(r.count(item.key)==before&&body==string(r.app.document.text()));
  cout<<"retired ref="<<item.ref<<" stale range/selection/reset/prepared submit, wrong key and blocked form rejected\n";
}
void unavailable(Rig& r) {
  auto writes=r.learning.files().io.writes;
  CHECK(r.learning.beginReset(id("鹿邮"))==CountResetStatus::Pending);
  r.resources.mount()->available=false;
  for(unsigned n=0;r.learning.resetBusy();++n){CHECK(n<1000);r.learning.service(false);}
  CHECK(r.learning.resetResult()==CountResetStatus::Unavailable||r.learning.resetResult()==CountResetStatus::Stale);
  CHECK(r.learning.files().io.writes==writes);
  r.resources.mount()->available=true;
  cout<<"lost mount Count unavailable/stale, writes=0\n";
}


void overlap(Rig& r){
  r.scheme(Rule::FullPinyin);r.query("luyou");CHECK(r.column("鹿邮")==2);
  auto accepted=r.learning.stats.body_accepted;
  r.tap(32);
  for(unsigned i=0;r.learning.stats.body_accepted==accepted;++i) {
    CHECK(i<50000);
    r.app.service(++r.now,false);
    r.learning.service(r.ime.active());r.ime.service(false);
    if(candidatePublicationPending(&r.ime,&r.app))r.frame=r.ime.framePresented();
    if(r.ime.composition()&&r.ime.composition()->snapshot().state==hanime_extension::CompositionState::AllSelected
       &&!r.ime.hasWork())r.tap(40);
  }
  CHECK(r.learning.stats.body_accepted==accepted+1);
  auto h=r.learning.health();
  CHECK(h.intent_pending||h.dirty||h.reserved||h.frozen_write||h.batches_pending);
  cout<<"Accepted overlapping learning pending="<<h.pending<<" dirty="<<h.dirty<<"\n";
  // Drive the existing state owner to a frozen write before the ranked request.
  for(unsigned j=0;j<10000&&!r.learning.health().frozen_write;++j)r.learning.service(false);
  CHECK(r.learning.health().frozen_write);
  auto before=r.learning.files().io.writes;
  measure(r,"jian",false,true);r.drain();
  CHECK(r.learning.files().io.writes>before&&r.count(id("鹿邮"))==1);
  CHECK(r.learning.personal()->healthy());
  CHECK(r.learning.personal()->persistence().saved_sequence==r.learning.fileInfo().sequence);
  r.save();
}
void highPage(Rig& r) {
  r.scheme(Rule::FullPinyin);
  r.query("jian");
  size_t n=0,seq=0;
  for(;;) {
    auto row=r.visible();
    CHECK(row.count<=7&&row.count);
    for(size_t col=0;col<row.count;++col){
      auto& item=row.items[col];CHECK(item.ordinal==seq++);
      if(item.ref<=242979)continue;
      string word(item.text.data(),item.bytes);
      cout<<"first extra row="<<n<<" position="<<col+1<<" ordinal="<<item.ordinal<<"\n";
      CHECK(n>0&&item.ordinal>=271);
      r.choose(word,1);
      CHECK(r.count(item.key)==1);
      r.query("jian");r.row(n);CHECK(r.column(word)>=0);
      r.reset(word);
      r.save();return;
    }
    CHECK(n<128);r.row(++n);
  }
}
void fallback(Rig& r){
  r.scheme(Rule::FullPinyin);
  RangeReader reader(r,"jian");
  draftor::memory::allocation_fail_after=0;
  reader.fetch(RangeDirection::First);
  draftor::memory::allocation_fail_after=-1;
  CHECK(reader.rank.memory_usage().replay_allocated_bytes==0);
  auto first=reader.page;
  reader.fetch(RangeDirection::After);reader.fetch(RangeDirection::Before);
  for(size_t i=0;i<first.size();++i)CHECK(reader.page[i].key==first[i].key);
  cout<<"optional replay allocation failure -> exact previous page restored\n";
}


void swapView(Rig& r) {
  using St=hanime_extension::Status;
  using CS=CompositionStatus;
  r.query("luyz");
  auto old=r.visible().items[2];CHECK(old.ref==242980&&old.key==id("鹿邮"));
  auto* window=r.ime.window();auto* c=r.ime.composition();
  CHECK(window->choose(2,r.frame)==ChoiceResult::Captured);
  for(unsigned n=0;window->busy();++n){window->service();CHECK(n<20000);}
  CHECK(c->snapshot().member_count==1);
  auto proof=c->snapshot().members[0].learning_source;CHECK(proof.eligible(old.ref));
  const_cast<ColdWords&>(r.ime.words()).retire();
  cout<<"RETIRED\n";
  string go;CHECK(std::getline(std::cin,go)&&go=="cold");
  Resources fresh(RESOURCE_ROOT);ColdWords next;
  next.start(fresh);for(unsigned n=0;next.pending();++n){
    CHECK(n<500000);fresh.service();next.step(fresh,r.font);
  }
  auto users=next.view();CHECK(users);
  auto range=users->lookup("xiaohe","luyz");CHECK(range.size==1);
  auto& item=*range.rows;CHECK(item.ref==old.ref&&item.key==id("陆邮")&&item.key!=old.key);
  auto config=compositionConfig(Rule::R1Xiaohe);config.users=users;
  hanime_extension::Composition newer(fresh.scheme,fresh.shared,Rule::R1Xiaohe,config);
  CHECK(newer.edit_raw(0,0,"luyz")==St::Ready&&newer.query_next()==St::Working);
  auto op=newer.operation();while(newer.tick(op,Resources::Budget).status==St::Working){}
  CHECK(newer.page().size==3&&newer.select(old.selection)==St::Stale);
  Sink sink;CompositionConfig cc;cc.users=users;
  CompositionCommitter comm(fresh.shared,sink,cc);
  CompositionMember forged{item.ref,item.key,{0,4},{},proof};
  CHECK(comm.prepare(fresh.shared.activation_handle(),{1,1,{0,4}},&forged,1).status==CS::Stale);
  CHECK(!sink.called&&!r.count(item.key));
  cout<<"same ref "<<item.ref<<" 鹿邮 -> 陆邮: fresh activation rejects old displayed selection and learning proof\n";
}
void brokenIndex(Rig& r) {
  CHECK(r.learning.personal()&&!r.learning.personal()->healthy());
  CHECK(r.count(id("鹿邮"))==3);
  r.deer(3,false,false);
  cout<<"derived index unavailable, authoritative Count=3, rank=1\n";
}


void maxcode(Rig& r){
  for(auto rule:{Rule::FullPinyin,Rule::R1Xiaohe}){
    r.scheme(rule);
    string code;
    for(int j=0;j<8;++j)code+=rule==Rule::FullPinyin?"zhuang":"vl";
    r.query(code);CHECK(r.visible().count==1&&r.column("庄庄庄庄庄庄庄庄")==0);
    cout<<"raw="<<code.size()<<" ";r.choose("庄庄庄庄庄庄庄庄",0);
  }
  r.save();
}
void run(Rig& r,string cmd) {
  auto k=id("鹿邮");
  if(cmd=="boot")return;
  if(cmd=="maxcode")return maxcode(r);
  if(cmd=="swap")return swapView(r);
  if(cmd=="broken-index")return brokenIndex(r);
  if(cmd=="overlap")return overlap(r);
  if(cmd=="high")return highPage(r);
  if(cmd=="fallback")return fallback(r);
  if(cmd=="stale")return stale(r);
  if(cmd=="actions")return actionTests(r);
  if(cmd=="unknown")return unavailable(r);
  if(cmd.rfind("cost-",0)==0)return measure(r,cmd.substr(5),false);
  if(cmd.rfind("order-",0)==0)return measure(r,cmd.substr(6),true);
  if(cmd=="long")return lengths(r);
  if(cmd=="alias")return alias(r);
  if(cmd=="scopes")return scopes(r);
  if(cmd=="learn"){
    r.deer(0,false,true);r.deer(1,true,true);r.deer(2,false,true);r.deer(3,true,true);
    CHECK(r.count(k)==3);
    auto* index=r.learning.personal();CHECK(index&&index->healthy()&&!index->cost().refs);
    cout<<"formal_refs="<<index->cost().refs<<" cert="<<index->persistence().saved_sequence
        <<" sequence="<<r.learning.fileInfo().sequence<<"\n";
    r.save();r.toggle();r.deer(0,true,true);r.toggle();r.deer(3,false,false);r.save();
  } else if(cmd=="missing"){
    CHECK(r.count(k)==3);r.query("luyz");CHECK(r.column("鹿邮")==-1);
    CHECK(r.visible().count==2);r.cancel();r.save();
  } else if(cmd=="restored"){
    r.deer(3,true,false);r.query("luyou");r.reset("鹿邮");
    r.deer(0,false,true);r.query("luyz");r.reset("鹿邮");r.save();
  } else if(cmd=="cold0"){r.deer(0,false,false);r.save();}
  else throw std::runtime_error("bad command");
}
int main(int argc,char**argv) {
  try {
    cout<<std::unitbuf;
    CHECK(argc>=2);
    CHECK(fs::canonical(L2_HOST_ROOT).string().find("/private/tmp/bgime-l2-")==0);
    fs::create_directories(r2::StateRoot);fs::create_directories(L2_HOST_ROOT "/TEST_DOCS");
    if(string(argv[1]).rfind("fault-",0)==0){faults(string(argv[1]).substr(6));return 0;}
    Rig rig;run(rig,argv[1]);cout<<"PASS "<<argv[1]<<"\n";return 0;
  }catch(const std::exception& e){std::cerr<<e.what()<<"\n";return 1;}
}
