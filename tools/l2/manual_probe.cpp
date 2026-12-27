// SPDX-License-Identifier: Apache-2.0
#define main runR1
#include "host.cpp"
#undef main
#include <fstream>
#include <sstream>
const string debut="奥斯特洛夫斯基", debutPy="ao si te luo fu si ji";
void reserveTest(Rig& r){
 Resources res(RESOURCE_ROOT);
 ColdWords store;store.start(res);
 for(unsigned i=0;i<100000&&store.pending();i++){res.service();store.step(res,r.font);}
 CHECK(store.registrations()==128);
 char a[49],b[17];CHECK(ColdWords::projectCode(debutPy,7,a,b));
 auto before=store.view()->lookup("full_pinyin",a);CHECK(!before.size&&!before.failed);
 auto keep=store.view()->lookup("full_pinyin","jian");CHECK(keep.size);
 bool ok=store.collect(res,r.font,&r.learning,debut,debutPy);
 cout<<store.message()<<" total="<<store.registrations()<<" "<<a<<" "<<b<<"\n";CHECK(ok);
 CHECK(store.registrations()==129);
 Registration reg;CHECK(store.get(0,reg)&&reg.local&&!reg.formal&&!reg.alsoPc);
 auto f=store.view()->lookup("full_pinyin",a),x=store.view()->lookup("xiaohe",b);
 CHECK(f.size==1&&x.size==1&&f.rows[0].key==id(debut)&&x.rows[0].key==id(debut));
 CHECK(keep.rows[0].key==store.view()->lookup("full_pinyin","jian").rows[0].key);
 CHECK(r.count(id(debut))==0);
}
#include "manual_tests.hpp"
int main(int argc,char** argv){
 try{
  cout<<std::unitbuf;
  CHECK(argc>=2&&fs::canonical(L2_HOST_ROOT).string().find("/private/tmp/bgime-l2-")==0);
  auto t=clockUs();Rig r;cout<<"boot_us="<<clockUs()-t<<"\n";string cmd=argv[1];
  if(cmd=="first"||cmd=="vertical")firstWord(r,cmd=="vertical");else if(cmd=="store")reserveTest(r);
  else if(cmd=="check"){
    char a[49],b[17];CHECK(ColdWords::projectCode(debutPy,7,a,b));
    r.scheme(Rule::FullPinyin);r.query(a);CHECK(r.column(debut)==0);r.cancel();
    r.scheme(Rule::R1Xiaohe);r.query(b);CHECK(r.column(debut)==0);r.cancel();CHECK(!r.count(id(debut)));
  }
  else if(cmd=="more")moreUi(r);
  else if(cmd=="overlap-ui")overlapUi(r);
  else if(cmd=="deer-still")deerCheck(r,2,false);
  else if(cmd=="erase"){deerCheck(r,2,false);removeWithAlt(r,"鹿邮","luyou",false);}
  else if(cmd=="hidden")hidden(r,"鹿邮");
  else if(cmd=="readd"){hidden(r,"鹿邮");add(r,"鹿邮","lu you");deerCheck(r,0,false);}
  else if(cmd=="pc-erase")removeWithAlt(r,"鹿邮","luyou",false);
  else if(cmd=="system-erase"){removeWithAlt(r,"路由","luyou",true);hidden(r,"路由");}
  else if(cmd=="system-hidden")hidden(r,"路由");
  else if(cmd=="sound")sound(r);
  else if(cmd=="fault")localFault(r,argv[2]);
  else if(cmd=="drop")manageErase(r);
  else if(cmd=="freeze")frozen(r);
  else if(cmd=="batch")batch(r,std::stoul(argv[2]));
  else if(cmd=="full")full(r);
  else if(cmd=="all-rows")allRows(r,std::stoul(argv[2]));
  else if(cmd=="dense")dense(r,argv[2],argc>3);
  else if(cmd=="scores")scoreExamples(r);
  else run(r,cmd);
  cout<<"PASS "<<cmd<<"\n";return 0;
 }catch(const std::exception& e){std::cerr<<e.what()<<"\n";return 1;}
}
