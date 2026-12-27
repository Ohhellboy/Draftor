// SPDX-License-Identifier: Apache-2.0
#include "word_display.hpp"
#include "horizontal_body.hpp"
#include "vertical_view.hpp"
#include "presentation_frame.hpp"
using M=ManualPage;
static uint8_t pixels[400][300];
void dot(int x,int y,bool ink){if(x>=0&&x<300&&y>=0&&y<400)pixels[y][x]=ink?0:255;}
void rect(int x,int y,int w,int h,bool ink){for(int j=0;j<h;++j)for(int i=0;i<w;++i)dot(x+i,y+j,ink);}
void screen(Rig& r,string name={}){
 auto& app=r.app;auto& ime=r.ime;
 memset(pixels,255,sizeof pixels);
 CHECK(prepareImePresentation(&ime,app));
 bool vertical=!app.horizontalImeSurface();
 s3app::MetadataFont small(r.font);
 s3app::editor_hud::title(app.currentName,vertical,small,[](int x,int y){dot(x,y,true);});
 s3app::VerticalPaintResult result;
 if(vertical){
  result=s3app::paintVerticalView(app,app.verticalPresentation(),&ime,r.font,r.now,{
   [](void*,draftor::vertical::Rect b,s3app::VerticalColor k){rect(b.x,b.y,b.width,b.height,k!=s3app::VerticalColor::White);},
   [](void*,uint16_t x,uint16_t y,s3app::VerticalColor k){dot(x,y,k!=s3app::VerticalColor::White);},nullptr,nullptr,true});
  CHECK(result.status==draftor::vertical::Status::Ready);
 }else{
  s3app::paintHorizontalBody(app,r.font,rect,[&](uint32_t cp,int x,int y,bool ink){
   auto g=r.font.glyph(cp);
   for(unsigned i=0;i<g.width;i++)for(unsigned j=0;j<g.height;j++)
    if(g.bits[j*g.stride+i/8]&(128>>(i%8)))dot(x+i+g.bearing,y+j,ink);
  });
 }
 auto ticket=ime.manualPaintTicket();
 s3app::WordPaint(r.font,rect,dot).draw(ime.lexiconPage(),vertical);
 const auto completed=clockUs();
 auto done=publishActivePresentation(app,&ime,app.presentationFrame(),result.ime);CHECK(done.accepted);
 r.frame=done.candidates;
 ime.manualPresented(ticket,completed);
 // Validate that the recorded transfer contains ink before synthesizing
 // a later physical press. No timestamp fabrication or sleep.
 size_t inked=0;
 for(const auto& line:pixels)for(auto p:line)inked+=p==0;
 CHECK(inked&&inked<sizeof pixels);
 if(!name.empty()){
  std::ofstream f(name+".pgm",std::ios::binary);f<<"P5\n300 400\n255\n";f.write((char*)pixels,sizeof pixels);CHECK(f.good());
 }
}
static void tap(Rig& r,unsigned u,unsigned m=0){
 // Existing serial scenarios model a user actually reviewing the preview.
 // Timing cases deliberately bypass this helper with Rig::send.
 if(u==40&&r.ime.lexiconPage().confirming())screen(r);
 r.tap(u,m);r.drain();
}
static void type(Rig& r,string s){for(char c:s)tap(r,c==' '?44:c-97+4);}
static void body(Rig& r,string s){CHECK(r.app.commitText(s,r.app.editStamp()));r.drain();screen(r);}
static void selectEnd(Rig& r,unsigned n){
 for(unsigned i=0;i<n;++i){tap(r,r.app.horizontalActive()?80:82,2);screen(r);}
 auto range=r.app.editor.selection();
 cout<<"span="<<range.begin<<".."<<range.end<<" n="<<n<<" horizontal="<<r.app.horizontalActive()<<"\n";
 CHECK(range.has_selection&&range.end-range.begin==3*n);
}
static void editPy(Rig& r,string py){
 auto& p=r.ime.lexiconPage();CHECK(p.mode==M::Preview||p.mode==M::Modify);
 while(p.at)tap(r,80);
 type(r,py);
}
static void checkBoth(Rig& r){
 char a[49],b[17];CHECK(ColdWords::projectCode(debutPy,7,a,b));
 for(bool full:{true,false}){
  r.scheme(full?Rule::FullPinyin:Rule::R1Xiaohe);r.query(full?a:b);CHECK(r.column(debut)==0);
  cout<<"input="<<(full?a:b)<<" item="<<debut<<" key=checked\n";
  CHECK(r.visible().items[0].key==id(debut));r.cancel();
 }
 CHECK(!r.count(id(debut)));
}
static void firstWord(Rig& r,bool vert){
 auto& p=r.ime.lexiconPage();auto& words=r.ime.words();
 CHECK(words.registrations()==128);
 std::set<string> before,after;
 for(unsigned i=0;i<128;++i){
  Registration x;CHECK(words.get(i,x));before.insert(string(x.word)+x.reading+x.source);CHECK(string(x.word)!=debut);
 }
 if(vert==r.app.horizontalActive())tap(r,61);
 body(r,"读书笔记\n作者是"+debut+"");selectEnd(r,7);
 auto old=r.app.editStamp();auto text=string(r.app.document.text());
 tap(r,13,1);CHECK(p.mode==M::Preview&&debut==p.item.word&&p.at==0);
 CHECK(!*p.py[0]&&string(p.py[1])=="si");
 type(r,"ao");screen(r,vert?"vertical":"horizontal");
 tap(r,41);CHECK(!p.open()&&old.selection==r.app.editStamp().selection);
 tap(r,13,1);type(r,"ao");auto t=clockUs();tap(r,40);cout<<"collect_us="<<clockUs()-t<<" result="<<p.hint<<" n="<<words.registrations()<<"\n";
 CHECK(!p.open()&&words.registrations()==129);
 CHECK(old.selection==r.app.editStamp().selection&&old.revision==r.app.editStamp().revision&&text==string(r.app.document.text()));
 Registration reg;CHECK(words.get(0,reg)&&reg.local&&!reg.formal&&!reg.alsoPc&&debutPy==reg.reading);
 for(unsigned i=1;i<129;++i){Registration x;CHECK(words.get(i,x));after.insert(string(x.word)+x.reading+x.source);}
 CHECK(before.size()==128&&after==before);
 checkBoth(r);
 CHECK(text==string(r.app.document.text()));
 cout<<"old128=identical Count=0 not_formal=1 selection=retained no_duplicate=1\n";
 tap(r,13,3);CHECK(p.mode==M::Library);screen(r,"library");tap(r,41);
}
static void add(Rig& r,string word,string py){
 body(r,word);selectEnd(r,word.size()/3);tap(r,13,1);
 editPy(r,py);tap(r,40);auto& p=r.ime.lexiconPage();
 cout<<"save="<<p.hint<<" total="<<r.ime.words().registrations()<<"\n";
 CHECK(!p.open()&&!r.ime.words().uncertain());
}
static string bodyString(Rig& r){return string(r.app.document.text());}
static void chooseFromLibrary(Rig& r,string code){
 tap(r,13,3);auto& p=r.ime.lexiconPage();CHECK(p.mode==M::Library);
 tap(r,9,1);CHECK(p.mode==M::Search);type(r,code);CHECK(p.found);
 tap(r,41);CHECK(p.mode==M::Library);
}
static void moreUi(Rig& r){
 auto& p=r.ime.lexiconPage();
 auto text=string("大鹿邮编辑部测试组");
 body(r,text);selectEnd(r,9);tap(r,13,1);CHECK(!p.open()&&p.blink==6);
 auto stamp=r.app.editStamp();auto now=p.tick;
 for(int i=1;i<=6;++i){r.ime.serviceVisuals(now+135*i);CHECK(p.blink==unsigned(6-i));}
 CHECK(stamp.selection==r.app.editStamp().selection&&text==bodyString(r));
 tap(r,79,2);screen(r);tap(r,13,1);CHECK(p.mode==M::Preview&&p.n==8);
 tap(r,31);CHECK(p.n==8);editPy(r,"lu you bian ji bu ce shi zu");tap(r,40);
 CHECK(r.ime.words().registrations()==129&&bodyString(r)==text);
 tap(r,29,1);CHECK(bodyString(r).empty());
 tap(r,13,1);CHECK(!p.open());
 body(r,"鹿a邮");selectEnd(r,0+1);tap(r,13,1);CHECK(!p.open());tap(r,80,2);tap(r,80,2);tap(r,13,1);CHECK(!p.open());
 tap(r,79);screen(r);
 r.scheme(Rule::FullPinyin);
 for(int i=0;i<4;i++){
  r.query("luyou");r.choose("路由",0);
 }
 auto before=bodyString(r);tap(r,13,1);CHECK(p.mode==M::Preview&&p.n==2&&p.available==8);
 tap(r,37);CHECK(p.n==8);tap(r,32);CHECK(p.n==3);tap(r,31);CHECK(p.n==2);tap(r,41);
 CHECK(before==bodyString(r));
 tap(r,80);tap(r,13,1);CHECK(!p.open());
 tap(r,9,1);CHECK(r.app.findOpen());r.app.find.setQuery("正文");tap(r,41);CHECK(!r.app.findOpen());
 chooseFromLibrary(r,"ji");auto i=p.index;
 tap(r,9,1);type(r,"ji");tap(r,40);CHECK(p.index!=i);screen(r,"search");
 tap(r,41);i=p.index;tap(r,79);CHECK(p.index==i+4);tap(r,80);CHECK(p.index==i);
 tap(r,81);tap(r,82);CHECK(p.index==i);tap(r,40);CHECK(p.mode==M::Detail);
 tap(r,41);tap(r,41);CHECK(!p.open()&&before==bodyString(r));
 CHECK(r.app.find.view().query=="正文");
 tap(r,9,1);CHECK(r.app.findOpen()&&r.app.find.view().query.empty());tap(r,41);
 cout<<"9 rejected, 3 flashes, shrink 8, undo once, invalid chars, four commits, 2/3/8, private find PASS\n";
}
static void deerCheck(Rig& r,unsigned n,bool vote){
 for(bool full:{false,true}){
  r.scheme(full?Rule::FullPinyin:Rule::R1Xiaohe);r.query(full?"luyou":"luyz");
  auto& row=r.visible();int i=r.column("鹿邮");
  CHECK(i>=0&&row.count==3&&r.count(id("鹿邮"))==n);
  cout<<"deer full="<<full<<" rank="<<i+1<<" count="<<n<<" total=3\n";
  CHECK(row.items[i].key==id("鹿邮"));
  if(full&&vote)r.choose("鹿邮",1);else r.cancel();
 }
}
static void overlapUi(Rig& r){
 auto& w=r.ime.words();auto& p=r.ime.lexiconPage();Registration x;
 add(r,"鹿邮","lu you");CHECK(w.get(0,x)&&x.local&&x.alsoPc&&x.id);
 bool seen=false;
 for(size_t i=1;i<w.registrations();++i){
  Registration a;CHECK(w.get(i,a));
  if(string(a.word)=="鹿邮"){CHECK(!a.local&&a.package==1&&a.id);seen=true;cout<<"L"<<x.id<<" + PC"<<a.package<<"/P"<<a.id<<"\n";}
 }
 CHECK(seen&&w.registrations()==129);tap(r,13,3);screen(r,"overlap");
 tap(r,7);CHECK(p.mode==M::Delete);tap(r,41);tap(r,41);
 tap(r,79);deerCheck(r,0,true);deerCheck(r,1,false);
 r.query("luyou");r.reset("鹿邮");CHECK(w.registrations()==129);
 deerCheck(r,0,true);CHECK(r.count(id("鹿邮"))==1);
 tap(r,13,1);CHECK(p.mode==M::Preview);tap(r,40);
 CHECK(w.registrations()==129&&r.count(id("鹿邮"))==1);
 deerCheck(r,1,true);CHECK(r.count(id("鹿邮"))==2);
}
static void removeWithAlt(Rig& r,string word,string code,bool system){
 auto& p=r.ime.lexiconPage();auto before=bodyString(r);
 r.scheme(Rule::FullPinyin);r.query(code);auto old=r.visible();int c=r.column(word);
 CHECK(c>=0);auto oldReset=r.event(c+30,true,1),oldChoose=r.event(c+30);
 auto oldFrame=r.frame;
 tap(r,30+c,4);CHECK(p.mode==M::AltDelete&&string(p.item.word)==word);
 if(system)CHECK(p.item.formal);
 tap(r,41);CHECK(!p.open()&&r.ime.raw()==code&&r.column(word)==c);
 tap(r,30+c,4);CHECK(p.mode==M::AltDelete);screen(r,"remove");
 auto t=clockUs();tap(r,40);cout<<"remove_us="<<clockUs()-t<<" "<<p.hint<<" raw="<<r.ime.raw()<<"\n";
 CHECK(!p.open()&&!r.ime.words().uncertain()&&r.ime.raw()==code&&r.ime.words().removed(id(word)));
 CHECK(r.count(id(word))==0);
 CHECK(oldReset.resource_owner!=r.ime.resourceOwner()&&r.ime.composition()->select(old.items[c].selection)!=hanime_extension::Status::Working);
 r.send(oldChoose);r.send(r.event(c+30,false));r.send(oldReset);r.send(r.event(c+30,false,1));r.drain();
 CHECK(before==bodyString(r)&&r.ime.raw()==code);
 if(r.ime.view()->count)CHECK(r.column(word)<0);
 cout<<"old page="<<oldFrame<<" new="<<r.frame<<" owners retired, text unchanged\n";r.cancel();
}
static void hidden(Rig& r,string name){
 CHECK(r.ime.words().removed(id(name))&&r.count(id(name))==0);
 for(bool full:{false,true}){
  r.scheme(full?Rule::FullPinyin:Rule::R1Xiaohe);r.query(full?"luyou":"luyz");
  CHECK(r.column(name)<0);r.cancel();
 }
}
static void sound(Rig& r){
 add(r,"行长","xing chang");auto& w=r.ime.words();auto& p=r.ime.lexiconPage();
 Registration old,row;CHECK(w.get(0,old)&&old.formal);
 tap(r,13,3);tap(r,40);tap(r,21);editPy(r,"hang zhang");tap(r,40);
 CHECK(p.mode==M::Library);tap(r,41);CHECK(w.get(0,row)&&old.id==row.id&&string(row.reading)=="hang zhang");
 for(bool full:{true,false}){
  r.scheme(full?Rule::FullPinyin:Rule::R1Xiaohe);char a[49],b[17];CHECK(ColdWords::projectCode(row.reading,2,a,b));
  string code=full?a:b;
  RangeReader rr(r,code);unsigned hits=0;
  auto dir=RangeDirection::First;
  do{rr.fetch(dir);dir=RangeDirection::After;
    for(auto& i:rr.page)if(i.key==id("行长")){++hits;CHECK(i.ref<=242979);}
  }while(rr.more);
  CHECK(hits==1);r.query(code);CHECK(r.column("行长")>=0);r.cancel();
  cout<<"revised "<<code<<" unique formal hit=1\n";
 }
}
static void localFault(Rig& r,string mode){
 auto& w=r.ime.words();bool del=mode.substr(0,2)=="d-";
 if(del){
  chooseFromLibrary(r,"luyou");CHECK(string(r.ime.lexiconPage().item.word)=="鹿邮");
  tap(r,7);CHECK(r.ime.lexiconPage().mode==M::Delete);mode.erase(0,2);
 }else{
  body(r,debut);selectEnd(r,7);tap(r,13,1);type(r,"ao");
 }
 auto before=bodyString(r);
 using F=r2::FaultOp;
 r2::fault={mode=="short"?F::Write:mode=="sync"?F::Sync:mode=="close"?F::Close:mode=="ack"?F::Write:F::Read,
   mode=="ack"?1u:0u,false,mode=="ack"?192u:0u};
 tap(r,40);
 cout<<"injected="<<r2::fault.fired<<" result="<<w.message()<<" uncertain="<<w.uncertain()<<" count="<<w.registrations()<<"\n";
 CHECK(r2::fault.fired&&w.uncertain()&&!r.ime.dailySafeToPowerOff()&&before==bodyString(r));
 auto length=fs::file_size(string(r2::StateRoot)+"/LOCAL.J01");r.drain();
 CHECK(length==fs::file_size(string(r2::StateRoot)+"/LOCAL.J01"));
}
static void manageErase(Rig& r){
 auto& p=r.ime.lexiconPage();
 chooseFromLibrary(r,"luyou");CHECK(string(p.item.word)=="鹿邮");
 tap(r,7);CHECK(p.mode==M::Delete);auto text=bodyString(r);tap(r,40);
 CHECK(p.mode==M::Library&&text==bodyString(r));tap(r,41);hidden(r,"鹿邮");
}
static void frozen(Rig& r){
 CHECK(r.learning.configure(r.learning.lambda(),false,true));
 r.scheme(Rule::FullPinyin);r.query("luyou");CHECK(r.column("鹿邮")==1&&r.count(id("鹿邮"))==2);
 r.choose("鹿邮",0);CHECK(r.count(id("鹿邮"))==2);
}
static void batch(Rig& r,unsigned expected){
 std::ifstream f("batch.tsv");CHECK(f.good());
 string w,py;size_t n=0;std::vector<uint64_t> times;
 auto& state=r.ime.words();auto before=state.registrations();
 while(std::getline(f,w,'\t')&&std::getline(f,py)){
  CHECK(r.app.commitText(w,r.app.editStamp()));
  r.app.navigator.sync();tap(r,80,2);tap(r,80,2);tap(r,13,1);
  editPy(r,py);auto start=clockUs();tap(r,40);times.push_back(clockUs()-start);++n;
  if(state.registrations()!=before+n)cout<<"at "<<n<<" "<<state.message()<<"\n";
  CHECK(state.registrations()==before+n);
  if(n==1||n%128==0)cout<<"active="<<state.registrations()<<" resident="<<state.resident()<<"\n";
  tap(r,79);
 }
 CHECK(n&&state.registrations()==expected);std::sort(times.begin(),times.end());
 cout<<"appends="<<n<<" p50="<<times[n/2]<<" p95="<<times[n*95/100]<<" max="<<times.back()<<" us\n";
}
static void full(Rig& r){
 auto& w=r.ime.words();CHECK(w.registrations()==4096);
 Registration x;CHECK(w.get(0,x));auto f=string(r2::StateRoot)+"/LOCAL.J01";
 auto n=fs::exists(f)?fs::file_size(f):0;
 body(r,debut);selectEnd(r,7);tap(r,13,1);type(r,"ao");tap(r,40);
 CHECK(w.registrations()==4096&&string(w.message())=="试验容量已满");
 Registration a;CHECK(w.get(0,a)&&string(a.word)==x.word);
 CHECK(n==(fs::exists(f)?fs::file_size(f):0));cout<<w.message()<<"\n";
}
static void allRows(Rig& r,unsigned expected){
 auto& w=r.ime.words();CHECK(w.registrations()==expected);
 std::map<string,std::vector<StableLexemeKey>> a,b;
 for(size_t i=0;i<expected;i++){
  Registration x;CHECK(w.get(i,x)&&!x.removed);
  char full[49],xh[17];CHECK(ColdWords::projectCode(x.reading,strlen(x.word)/3,full,xh));
  a[full].push_back(id(x.word));b[xh].push_back(id(x.word));
 }
 for(bool full:{true,false})for(auto& [code,keys]:full?a:b){
  std::sort(keys.begin(),keys.end());keys.erase(unique(keys.begin(),keys.end()),keys.end());
  auto range=w.view()->lookup(full?"full_pinyin":"xiaohe",code);CHECK(!range.failed&&range.size==keys.size());
  for(size_t i=0;i<keys.size();++i)CHECK(range.rows[i].key==keys[i]);
 }
 cout<<"registration coverage="<<expected<<" full_buckets="<<a.size()<<" xh_buckets="<<b.size()<<"\n";
}
static void dense(Rig& r,string code,bool xh){
 r.scheme(xh?Rule::R1Xiaohe:Rule::FullPinyin);r.query(code);
 RangeReader reader(r,code);std::vector<RankItem> seen;auto dir=RangeDirection::First;
 do{reader.fetch(dir);dir=RangeDirection::After;seen.insert(seen.end(),reader.page.begin(),reader.page.end());}while(reader.more);
 size_t start=seen.size()-reader.page.size();
 while(start){
  reader.fetch(RangeDirection::Before);CHECK(reader.page.size()==std::min<size_t>(7,start));
  start-=reader.page.size();
  for(size_t i=0;i<reader.page.size();++i){
   auto& z=reader.page[i];auto& k=seen[i+start];CHECK(z.key==k.key&&z.ref==k.ref&&z.score==k.score);
  }
  CHECK(reader.more==(start!=0));
 }
 cout<<"dense total="<<seen.size()<<" full_scans="<<reader.rank.statistics().full_scans<<" fallback="<<r.learning.personal()->cost().local_fallbacks<<"\n";
 for(auto& i:seen)cout<<"ITEM "<<format_slk1(i.key)<<" "<<i.score<<" "<<i.ref<<" "<<i.effective_count<<"\n";
}
namespace ime_device::l2 {int64_t priced(const RankItem*,unsigned,const StableLexemeKey&,int32_t);}
static void scoreExamples(Rig& r){
 RankItem a[3];StableLexemeKey k;k.bytes[0]=55;
 auto value=[&](unsigned n){return ime_device::l2::priced(a,n,k,0);};
 CHECK(value(0)==-1);
 a[0].score=100;a[1].score=98;a[2].score=96;
 CHECK(value(1)==99&&value(2)==97&&value(3)==97);
 RankRule rule{ARev1PolicyRevision,0};
 a[0].score=20000000;a[1].score=10000000;a[2].score=10;
 auto cap=value(3);auto ceiling=rank_score_from_raw(10,3,rule);
 CHECK(rank_score_from_raw(cap,0,rule)<ceiling&&rank_score_from_raw(cap+1,0,rule)>ceiling);
 cout<<"cap="<<cap<<" 98/96=97\n";
 unsigned tested=0;
 for(int delta=0;delta<3;++delta)for(int gap=0;gap<=1;++gap)for(int j=1;j<8;++j){
  a[0].score=98+delta;a[1].score=98;a[2].score=98-gap;
  for(int i=0;i<3;i++)a[i].key.bytes[0]=2+i*2;
  if(j%2==0)continue;
  k.bytes[0]=j;
  auto rank=[&](int x){int pos=1;for(auto& it:a)if(it.score>x||(it.score==x&&it.key<k))++pos;return pos;};
  auto got=value(3);int want=0;
  for(int pos:{3,2,4}){for(int x=96;x<103;++x)if(rank(x)==pos){want=x;break;}if(want)break;}
  CHECK(rank(got)!=1&&rank(got)==rank(want));if(rank(got)<4)CHECK(got==want);++tested;
 }
 cout<<"tie cases="<<tested<<"\n";
 r.scheme(Rule::R1Xiaohe);
 char f[49],x[17];CHECK(ColdWords::projectCode("jian zi",2,f,x));
 r.query(x);auto best=r.visible().items[0].key;r.cancel();
 add(r,"见字","jian zi");r.query(x);CHECK(best==r.visible().items[0].key);
 r.row(1);CHECK(r.column("见字")>=0);
 auto place=r.visible().items[r.column("见字")].ordinal+1;CHECK(place==8);
 cout<<"见字 "<<x<<" protected first="<<format_slk1(best)<<" position="<<place<<"\n";r.cancel();
}
