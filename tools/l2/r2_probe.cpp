// SPDX-License-Identifier: Apache-2.0
// Identical Host-only executable for both versions. No product telemetry.
#define main original_l2_driver
#include "host.cpp"
#undef main
#include "raw_edit_admission.hpp"
#include <fstream>
#include <cstddef>
#include <cstdlib>

// Requested payload high water, before allocator metadata. This executable
// supplies the Host memory port instead of pulling core_memory.o from the .a.
namespace tracked {
struct Counter {
  size_t live=0, start=0, high=0;
  void reset(){start=high=live;}
  void add(size_t n){live+=n;high=std::max(high,live);}
  size_t peak()const{return high-start;}
} heap,ext;
struct alignas(__STDCPP_DEFAULT_NEW_ALIGNMENT__) Header {size_t len;};
void* get(size_t n,Counter& c) noexcept {
  if(n>SIZE_MAX-sizeof(Header))return nullptr;
  auto p=static_cast<Header*>(std::malloc(sizeof(Header)+n));
  if(!p)return nullptr;
  p->len=n;c.add(n);return p+1;
}
void put(void* q,Counter& c) noexcept {
  if(!q)return;
  auto p=static_cast<Header*>(q)-1;
  c.live-=p->len;std::free(p);
}
void reset(){heap.reset();ext.reset();}
}
void* operator new(size_t n){auto q=tracked::get(n,tracked::heap);if(!q)throw std::bad_alloc();return q;}
void* operator new[](size_t n){return ::operator new(n);}
void* operator new(size_t n,const std::nothrow_t&) noexcept {return tracked::get(n,tracked::heap);}
void* operator new[](size_t n,const std::nothrow_t&) noexcept {return tracked::get(n,tracked::heap);}
void operator delete(void* q,const std::nothrow_t&) noexcept {::operator delete(q);}
void operator delete[](void* q,const std::nothrow_t&) noexcept {::operator delete(q);}
void operator delete(void* q) noexcept {tracked::put(q,tracked::heap);}
void operator delete[](void* q) noexcept {::operator delete(q);}
void operator delete(void* q,size_t) noexcept {::operator delete(q);}
void operator delete[](void* q,size_t) noexcept {::operator delete(q);}
namespace draftor::memory {
long allocation_fail_after=-1;
AllocationStats allocation_stats{};
void* allocate(size_t n) noexcept {
  if(!n)return nullptr;
  ++allocation_stats.calls;allocation_stats.requested_bytes+=n;
  if(!allocation_fail_after){++allocation_stats.failures;return nullptr;}
  if(allocation_fail_after>0)--allocation_fail_after;
  void* q=tracked::get(n,tracked::ext);
  if(q)++allocation_stats.live_allocations;else ++allocation_stats.failures;
  return q;
}
void release(void* p) noexcept {
  if(!p)return;
  --allocation_stats.live_allocations;tracked::put(p,tracked::ext);
}
}
using StatusX=hanime_extension::Status;
struct Sample {
  Rig& r;
  IoCounters ri;
  LearningIo st;
  StateV3Diagnostics d;
  r1::IndexCost xi;
  RankStatistics prev;
  Sample(Rig& rig,RankStatistics p={},bool reset=true):r(rig),ri(metrics.io()),st(r.learning.files().io),
    d(r.learning.stateDiagnostics()),xi(r.learning.personal()->cost()),prev(p){if(reset)tracked::reset();}
  void print(const char* phase,RankStatistics cur,unsigned cancel=0) {
    auto e=tracked::ext.peak(),h=tracked::heap.peak(),el=tracked::ext.live,hl=tracked::heap.live;
    auto io=metrics.io()-ri;auto f=r.learning.files().io;auto x=r.learning.personal()->cost();
    auto b=r.learning.stateDiagnostics();
    cout<<"COST "<<phase<<" work="<<cur.work_items-prev.work_items
        <<" resources="<<io.reads<<" bytes="<<io.bytes
        <<" state="<<f.reads-st.reads<<" state_bytes="<<f.read_bytes-st.read_bytes
        <<" writes="<<f.writes-st.writes<<" write_bytes="<<f.write_bytes-st.write_bytes
        <<" scalar="<<cur.count_lookups-prev.count_lookups
        <<" direct_keys="<<x.count_queries-xi.count_queries
        <<" batches="<<b.batch_begins-d.batch_begins<<" batch_keys="<<b.batch_members-d.batch_members
        <<" batch_bytes_high="<<b.batch_peak_bytes
        <<" batch_sort="<<b.batch_sort_steps-d.batch_sort_steps
        <<" tail="<<b.batch_tail_frames-d.batch_tail_frames<<" stream="<<b.batch_stream_records-d.batch_stream_records
        <<" marked="<<x.personal_members-xi.personal_members<<" facts="<<x.facts-xi.facts
        <<" extras="<<x.merge_rows-xi.merge_rows<<" moves="<<x.sort_steps-xi.sort_steps
        <<" sort="<<cur.sort_work-prev.sort_work<<" scans="<<cur.full_scans-prev.full_scans
        <<" index_reads="<<x.reads-xi.reads<<" index_bytes="<<x.read_bytes-xi.read_bytes
        <<" fallback="<<x.local_fallbacks-xi.local_fallbacks
#ifdef R2_MIXED_TEST
        <<" reason="<<(x.local_fallbacks==xi.local_fallbacks?"NONE":x.last_fallback)
#else
        <<" reason=NONE"
#endif
        <<" restarts="<<cur.count_revision_restarts-prev.count_revision_restarts
        <<" state_fallbacks="<<cur.state_fallback_restarts-prev.state_fallback_restarts
        <<" cancels="<<cancel<<" advances="<<cur.advance_calls-prev.advance_calls
        <<" ext_peak="<<e<<" heap_peak="<<h<<" ext_live="<<el<<" heap_live="<<hl<<"\n";
  }
};
void item(const char* kind,const RankItem& x){
  cout<<kind<<" "<<format_slk1(x.key)<<" "<<x.score<<" "<<x.ref<<" "<<x.effective_count<<"\n";
}
void cost(Rig& r,string code) {
  Sample first(r);
  RangeReader rr(r,code);rr.fetch(RangeDirection::First);first.print("first",rr.rank.statistics());
  auto page=rr.page;
  for(auto& it:page)item("FIRST",it);
  if(rr.more){
    Sample second(r,rr.rank.statistics());rr.fetch(RangeDirection::After);second.print("next",rr.rank.statistics());
    for(auto& it:rr.page)item("NEXT",it);
    Sample third(r,rr.rank.statistics());rr.fetch(RangeDirection::Before);third.print("back",rr.rank.statistics());
    CHECK(page.size()==rr.page.size());
    for(size_t i=0;i<page.size();++i){CHECK(page[i].key==rr.page[i].key);item("BACK",rr.page[i]);}
  }else cout<<"NO_NEXT has_more=0\n";
  CHECK(r.learning.personal()->healthy());
}
void check128(Rig& r,const char* keys){
  auto x=r.learning.fileInfo();
  CHECK(x.sequence==128&&x.snapshot_keys==96&&x.tail_frames==32);
  auto ix=r.learning.personal();
  CHECK(ix->cost().refs==64&&ix->persistence().saved_sequence==128);
  std::ifstream in(keys);string s;std::set<StableLexemeKey> seen;
  while(std::getline(in,s)){
    auto k=id(s);CHECK(seen.insert(k).second&&r.count(k)==1);cout<<"KEY "<<format_slk1(k)<<" 1\n";
  }
  CHECK(seen.size()==128&&!r.count(id("鹿邮")));
  cout<<"VERIFIED sequence=128 refs=64 keys=128 鹿邮=0\n";
}
void promote(Rig& r) {
  r.query("jian");r.row(1);int c=r.column("兼");CHECK(c>=0&&r.visible().items[c].ordinal==7);
  CHECK(r.count(id("兼"))==1);
  r.choose("兼",1);CHECK(r.count(id("兼"))==2);
  r.query("jian");CHECK(r.column("兼")==5);r.cancel();r.save();
  cout<<"PROMOTED 兼 8 -> 6 Count=2 saved\n";
}
void enqueue(Rig& r,bool high) {
  string word=high?"兼":"鹿邮";
  r.query(high?"jian":"luyou");if(high)r.row(1);
  int col=r.column(word);CHECK(col>=0);
  auto accepted=r.learning.stats.body_accepted;
  r.tap(30+col);
  for(unsigned i=0;accepted==r.learning.stats.body_accepted;++i) {
    CHECK(i<50000);r.app.service(++r.now,false);
    r.learning.service(r.ime.active());r.ime.service(false);
    if(candidatePublicationPending(&r.ime,&r.app))r.frame=r.ime.framePresented();
    if(r.ime.composition()&&r.ime.composition()->snapshot().state==hanime_extension::CompositionState::AllSelected
       &&!r.ime.hasWork())r.tap(40);
  }
  CHECK(r.learning.stats.body_accepted==accepted+1);
  auto t=r.ime.receipt().learning_ticket();
  CHECK(t.receipt().members==1&&t.member(0).key==id(word));
  cout<<"ACCEPT "<<word<<" rev="<<r.learning.counts()->view().count_revision
      <<" body="<<r.app.document.text().size()<<"\n";
}
void pending(Rig& r,bool during,bool high){
  auto owner=r.learning.counts();
  auto old=owner->view().count_revision;
  enqueue(r,high);
  CHECK(owner->view().count_revision==old);
  auto settle=[&]{
    for(unsigned i=0;owner->view().count_revision==old;++i){CHECK(i<50000);r.learning.service(false);}
    CHECK(owner->view().count_revision==old+1);
  };
  if(!during){
    Sample before(r);settle();
    for(unsigned i=0;r.learning.hasWork();++i){CHECK(i<50000);r.learning.service(false);}
    before.print("settle",{});
  }
  auto cfg=compositionConfig(Rule::FullPinyin);cfg.users=r.ime.words().view();
  r.learning.configure(cfg,&r.resources);
  hanime_extension::Composition comp(r.resources.scheme,r.resources.shared,r.resources.policy(),cfg);
  CHECK(comp.edit_raw(0,0,"jian")==StatusX::Ready);
  auto snap=comp.snapshot();
  cout<<"BEGIN input="<<snap.input_id<<" revision="<<snap.revision<<" raw="<<snap.raw
      <<" count_rev="<<owner->view().count_revision<<" auto="<<r.app.persistence.backgroundSaveActive()<<"\n";
  Sample all(r);
  CHECK(comp.choose_prefix(4)==StatusX::Working);
  auto op=comp.operation();bool changed=false;
  unsigned i=0;size_t extra=0;
  auto start=r.learning.files().io.reads;
  while(true){
    CHECK(++i<100000);
    auto s=comp.tick(op,Resources::Budget);
    extra+=s.local_work;
    CHECK(s.core_cost.read_calls<=1&&s.core_cost.read_bytes<=1024&&s.core_cost.work_items<=1024);
    if(s.status==StatusX::PageReady)break;
    CHECK(s.status==StatusX::Working);
    if(during&&!changed&&(high?i==1:r.learning.files().io.reads>=start+4)){
      CHECK(!comp.page().size);all.print("discarded",comp.rank_statistics());
      Sample mutation(r,comp.rank_statistics(),false);settle();changed=true;
      mutation.print("mutation",comp.rank_statistics());
      CHECK(!comp.page().size);
      cout<<"REVISION tick="<<i<<" new="<<owner->view().count_revision<<"\n";
    }
  }
  all.print(during?"during":"stable",comp.rank_statistics());
  auto p=comp.page();CHECK(p.mode==ScoringMode::Exact&&p.size==cfg.page_items&&p.has_more);
  CHECK(comp.snapshot().revision==snap.revision&&comp.snapshot().input_id==snap.input_id);
  CHECK(comp.rank_statistics().count_revision_restarts==unsigned(during)&&during==changed);
  CHECK(comp.ranking_is_current());
  for(size_t j=0;j<p.size;++j)item("PAGE",p.items[j]);
  CHECK(!high||(p.items[5].ref==169462&&p.items[5].effective_count==2));
  cout<<"END ticks="<<i<<" local="<<extra<<" revision="<<comp.snapshot().revision
      <<" count_rev="<<owner->view().count_revision<<" auto="<<r.app.persistence.backgroundSaveActive()<<"\n";
  auto after=r.learning.files().io;
  for(unsigned j=0;r.learning.hasWork();++j){CHECK(j<50000);r.learning.service(false);}
  CHECK(r.count(id(high?"兼":"鹿邮"))==(high?2:1));
  cout<<"FLUSH state_writes="<<r.learning.files().io.writes-after.writes<<" seq="<<r.learning.fileInfo().sequence<<"\n";
}


void interrupt(Rig& r,string cmd) {
  auto owner=r.learning.counts();
  Sample sample(r);
  RangeReader reader(r,"jian");
  auto& rank=reader.rank;
  auto& t=reader.ticket;
  CHECK(rank.request_range(RangeDirection::First,nullptr,7,reader.out,7,&t)==RankStatus::InProgress);
  RankStatus st;
  size_t iterations=0;
  auto one=[&]{
    auto s=rank.advance(t,{1,1024,32});st=s.status;
    CHECK(s.cost.work_items<=32&&s.cost.read_calls<=1&&s.cost.read_bytes<=1024&&++iterations<50000);
  };
  while(!owner->counts_memory()){one();CHECK(st==RankStatus::InProgress||st==RankStatus::WaitingState);}
  auto initial=owner->counts_memory();CHECK(initial>0);
  auto s=rank.advance(t,{1,1024,32,[](void*){return true;},nullptr});
  CHECK(!s.cost.work_items&&!s.cost.read_calls&&!rank.result(t).size);
  if(cmd=="abort"){
    rank.cancel(t);CHECK(!owner->counts_memory());one();CHECK(st==RankStatus::Cancelled);
  }else{
    if(cmd=="retire")const_cast<ColdWords&>(r.ime.words()).retire();
    else if(cmd=="lost")r.resources.mount()->available=false;
    else if(cmd=="readfail")CHECK(const_cast<LearningFiles&>(r.learning.files()).close(r.learning.fileInfo().active_file));
    else if(cmd=="replace"){
      auto next=owner->begin_count(owner->view(),id("兼"));CHECK(next.revision);
      one();CHECK(st==RankStatus::Stale);
      CountResult c;
      do{c=owner->advance_count(next,{1,256,32});}while(c.status==CountStatus::Pending);
      CHECK(c.status==CountStatus::Found&&c.count==1);owner->cancel_count(next);
    }else CHECK(false);
    if(cmd!="replace")do{one();}while(st==RankStatus::InProgress||st==RankStatus::WaitingState);
    CHECK(st==RankStatus::Stale||st==RankStatus::StateUnavailable);
  }
  CHECK(!owner->counts_memory()&&!rank.result(t).size);
  const auto initial_status=st;
  if(cmd=="readfail"){
    CHECK(st==RankStatus::StateUnavailable);
    CHECK(rank.restart_rank(ScoringMode::BaseOnly)==RankStatus::InProgress);
    CHECK(rank.request_range(RangeDirection::First,nullptr,7,reader.out,7,&t)==RankStatus::InProgress);
    do{one();}while(st==RankStatus::InProgress||st==RankStatus::WaitingState);
    auto result=rank.result(t);
    CHECK(st==RankStatus::Ready&&result.mode==ScoringMode::BaseOnly&&result.reason==BaseOnlyReason::StateUnavailable);
    CHECK(rank.statistics().state_fallback_restarts==1);
    rank.release(t);
    cout<<"No exact result, explicit BaseOnly/StateUnavailable restart verified\n";
  }
  sample.print(cmd.c_str(),rank.statistics(),cmd=="abort");
  cout<<"FAIL_CLOSED initial_status="<<int(initial_status)<<" batch_live_before="<<initial<<" exact_items=0 released=1\n";
}
void revision(Rig& r){
  auto cfg=compositionConfig(Rule::FullPinyin);cfg.users=r.ime.words().view();r.learning.configure(cfg,&r.resources);
  hanime_extension::Composition comp(r.resources.scheme,r.resources.shared,r.resources.policy(),cfg);
  CHECK(comp.edit_raw(0,0,"jian")==StatusX::Ready);
  for(bool append:{true,false}){
    auto before=comp.snapshot();
    CHECK(comp.choose_prefix(4)==StatusX::Working);auto op=comp.operation();
    for(size_t i=0;!r.learning.counts()->counts_memory();++i){
      CHECK(i<50000&&comp.tick(op,{1,1024,32}).status==StatusX::Working);
    }
    CHECK(comp.cancel(op)==StatusX::Cancelled);
    CHECK(!r.learning.counts()->counts_memory());
    CHECK(comp.edit_raw(append?4:3,4,append?"g":"")==StatusX::Ready);
    CHECK(comp.snapshot().raw==(append?"jiang":"jia")&&comp.snapshot().revision>before.revision);
    CHECK(comp.choose_prefix(comp.snapshot().raw.size())==StatusX::Working);
    CHECK(comp.tick(op,Resources::Budget).status==StatusX::Stale&&!comp.page().size);
    auto current=comp.operation();StatusX status;
    do{status=comp.tick(current,Resources::Budget).status;}while(status==StatusX::Working);
    CHECK(status==StatusX::PageReady&&comp.page().size&&comp.page().end==comp.snapshot().raw.size());
    cout<<"CANCEL input="<<before.input_id<<" revision="<<before.revision<<" -> "<<comp.snapshot().revision
        <<" raw="<<comp.snapshot().raw<<" old=Stale fresh=PageReady\n";
    CHECK(comp.edit_raw(0,comp.snapshot().raw.size(),"jian")==StatusX::Ready);
  }
}
void unavailablePage(Rig& r) {
  auto cfg=compositionConfig(Rule::FullPinyin);
  cfg.users=r.ime.words().view();r.learning.configure(cfg,&r.resources);
  hanime_extension::Composition c(r.resources.scheme,r.resources.shared,r.resources.policy(),cfg);
  CHECK(c.edit_raw(0,0,"jian")==StatusX::Ready&&c.choose_prefix(4)==StatusX::Working);
  auto op=c.operation();
  for(unsigned i=0;!r.learning.counts()->counts_memory();++i)
    CHECK(i<50000&&c.tick(op,{1,1024,32}).status==StatusX::Working);
  CHECK(const_cast<LearningFiles&>(r.learning.files()).close(r.learning.fileInfo().active_file));
  StatusX status;
  unsigned i=0;
  do{CHECK(++i<50000);status=c.tick(op,Resources::Budget).status;}while(status==StatusX::Working);
  auto page=c.page();
  if(status==StatusX::PageReady){
    CHECK(page.size&&page.mode==ScoringMode::BaseOnly&&page.reason==BaseOnlyReason::StateUnavailable);
    cout<<"UNAVAILABLE explicit BaseOnly/StateUnavailable, no exact page\n";
  }else{
    CHECK(!page.size&&(status==StatusX::Stale||status==StatusX::ResourceError));
    cout<<"UNAVAILABLE rejected "<<hanime_extension::name(status)<<"\n";
  }
}
void admission(Rig& r,bool cache) {
  // Grow the three vectors normally, fail exactly the one batch allocation.
  auto before=draftor::memory::allocation_stats.failures;
  auto ix=r.learning.personal();auto n=ix->cost().local_fallbacks;
  draftor::memory::allocation_fail_after=cache?2:3;
  cost(r,"jian");draftor::memory::allocation_fail_after=-1;
  CHECK(ix->healthy()&&ix->cost().local_fallbacks==n+3);
  CHECK(draftor::memory::allocation_stats.failures>before&&!r.learning.counts()->counts_memory());
#ifdef R2_MIXED_TEST
  CHECK(string(ix->cost().last_fallback)==(cache?"RANGE_ALLOC":"BATCH_ADMISSION"));
#endif
  cout<<"FALLBACK failed optional admission, exact scalar with real Count\n";
}
// Sampling at service boundaries only. A visible row is a Host frame
// acknowledgement here, never a timestamp inferred for the original device.
void typing(Rig& r) {
  for(char ch:string("jia")){r.tap(ch-'a'+4);r.drain();}
  CHECK(r.ime.raw()=="jia"&&r.column("家")==0);
  auto *w=r.ime.window();auto *c=r.ime.composition();
  auto log=[&](const char* tag,unsigned tick){
    auto sn=c->snapshot();
    auto stats=c->rank_statistics();
    cout<<"EVENT "<<tag<<" tick="<<tick<<" input="<<sn.input_id<<" revision="<<sn.revision
        <<" query="<<w->querySerial()<<" raw="<<sn.raw<<" busy="<<w->busy()<<" page="<<c->page().size
        <<" view="<<w->view().count<<" starts="<<stats.input_starts<<" work="<<stats.work_items<<"\n";
  };
  auto before=c->rank_statistics();auto rev=c->snapshot().revision;auto serial=w->querySerial();
  log("jia",0);
  Sample live(r,before);r.tap('n'-'a'+4);
  CHECK(c==r.ime.composition()&&c->snapshot().revision>rev&&w->querySerial()>serial);
  CHECK(r.ime.raw()=="jian"&&!c->page().size&&!w->view().count);
  log("n_handled",0);
  bool first=false,page=false;
  for(unsigned tick=1;;++tick){
    CHECK(tick<200000);
    r.app.service(++r.now,false);r.learning.service(r.ime.active());
    r.ime.service(false);
    if(!first&&c->rank_statistics().input_starts>before.input_starts){first=true;log("rank_observed",tick);}
    if(!page&&c->page().size){page=true;log("page_ready",tick);}
    if(candidatePublicationPending(&r.ime,&r.app))r.frame=publishVisibleCandidate(&r.ime,&r.app);
    if(w->view().count){
      r.frame=r.ime.framePresented();log("row_ack",tick);
      CHECK(first&&page&&r.column("开")==0&&r.column("见")==1&&r.column("间")==2);
      break;
    }
  }
  live.print("typed",c->rank_statistics());
  r.drain();r.cancel();
  Sample repeated(r,c->rank_statistics());
  r.query("jian");CHECK(r.column("开")==0&&r.column("见")==1);
  repeated.print("repeat",c->rank_statistics());
  r.cancel();CHECK(r.app.document.text().empty());
}

void endpoints(Rig& r) {
  RangeReader rr(r,"luyoubianjibu");
  rr.fetch(RangeDirection::First);
  CHECK(!rr.more&&rr.page.size()==1&&rr.page.front().key==id("鹿邮编辑部"));
  CHECK(rr.page.front().score==rank_score_from_raw(-1,0,{ARev1PolicyRevision,0}));
  for(auto dir:{RangeDirection::After,RangeDirection::Before}){
    CHECK(rr.rank.request_range(dir,dir==RangeDirection::After?&rr.last:&rr.first,7,rr.out,7,&rr.ticket)==RankStatus::InProgress);
    RankStatus st;
    unsigned i=0;
    do{st=rr.rank.advance(rr.ticket,Resources::Budget).status;CHECK(++i<10000);}
    while(st==RankStatus::InProgress||st==RankStatus::WaitingState);
    CHECK(st==RankStatus::RangeExhausted&&!rr.rank.result(rr.ticket).size&&!rr.rank.result(rr.ticket).has_more);
    rr.rank.release(rr.ticket);
  }
  cout<<"PURE raw=-1 no official rows, one exact item, both ends RangeExhausted\n";
}
void resumeRange(Rig& r){
  RangeReader rr(r,"jian");auto& rank=rr.rank;
  rr.fetch(RangeDirection::First);auto page=rr.page;
  CHECK(rank.request_range(RangeDirection::After,&rr.last,7,rr.out,7,&rr.ticket)==RankStatus::InProgress);
  RankTicket old=rr.ticket;
  CHECK(rank.advance(old,{1,1024,2}).status==RankStatus::InProgress);
  CHECK(rank.abandon_range(old)&&!rank.range_is_current(old));
  CHECK(rank.boundary_is_current(rr.last));
  rr.fetch(RangeDirection::After);for(auto& x:rr.page)item("NEXT",x);
  rr.fetch(RangeDirection::Before);CHECK(page.size()==rr.page.size());
  for(size_t n=0;n<page.size();++n)CHECK(page[n].key==rr.page[n].key);
  cout<<"RESUME old range retired, previous boundary preserved, accurate next + back\n";
}

int main(int argc,char** argv){
 try{
  cout<<std::unitbuf;
  CHECK(argc>=2&&fs::canonical(L2_HOST_ROOT).string().find("/private/tmp/bgime-l2-")==0);
  fs::create_directories(r2::StateRoot);fs::create_directories(L2_HOST_ROOT "/TEST_DOCS");
  string cmd=argv[1];tracked::reset();Rig r;
  auto e=tracked::ext.peak(),h=tracked::heap.peak();
  cout<<"STARTUP ext_peak="<<e<<" heap_peak="<<h<<" ext_live="<<tracked::ext.live<<" heap_live="<<tracked::heap.live
      <<" state="<<r.learning.files().io.reads<<" state_bytes="<<r.learning.files().io.read_bytes
      <<" resources="<<metrics.io().reads<<" bytes="<<metrics.io().bytes<<"\n";
  r.scheme(Rule::FullPinyin);
  auto ix=r.learning.personal();CHECK(ix&&ix->healthy()&&ix->persistence().coverage_complete);
  if(cmd=="cost")cost(r,argv[2]);
  else if(cmd=="all")measure(r,argv[2],true);
  else if(cmd=="verify")check128(r,argv[2]);
  else if(cmd=="promote")promote(r);
  else if(cmd=="typing")typing(r);
  else if(cmd=="endpoints")endpoints(r);
  else if(cmd=="resume")resumeRange(r);
  else if(cmd=="stable"||cmd=="during")pending(r,cmd=="during",argc>2&&string(argv[2])=="high");
  else if(cmd=="edit")revision(r);
  else if(cmd=="admission"||cmd=="cachefail")admission(r,cmd=="cachefail");
  else if(cmd=="unavailable")unavailablePage(r);
#ifdef R2_MIXED_TEST
  else if(cmd=="bounds"){
    int32_t weight=0;
    CHECK(extra_weight(0,0,0,weight)&&weight==-1);
    CHECK(extra_weight(2LL*INT32_MIN+1,INT32_MIN,0,weight)&&weight==INT32_MIN);
    CHECK(!extra_weight(2LL*INT32_MIN,INT32_MIN,0,weight)&&!extra_weight(INT64_MIN,0,0,weight));
    CHECK(!extra_weight(2LL*INT32_MAX,INT32_MIN,0,weight)&&!extra_weight(INT64_MAX,0,0,weight));
    CHECK(!extra_weight(0,0,UINT32_MAX,weight)&&extra_weight(2LL*INT32_MAX,INT32_MAX,UINT32_MAX-1,weight));
  }
#endif
  else interrupt(r,cmd);
  cout<<"PASS "<<cmd<<"\n";
 }catch(const std::exception& e){std::cerr<<"ERROR "<<e.what()<<"\n";return 1;}
}
