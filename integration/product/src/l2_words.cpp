// SPDX-License-Identifier: Apache-2.0
#include "l2_words.hpp"
#if BGIME_L2_R1_TEST_ONLY
#include "l2_spelling.hpp"
#include "relation_pin.hpp"
#include "bitmap_dimensions.hpp"
#include "l2_readings.hpp"
#include "learning_trial.hpp"
#include "hanime/base_order.hpp"
#include "hanime/score_policy.hpp"
#include "r2_storage.hpp"
#include "hanime/bounded_output.hpp"
#include "hanime/exact_ranker.hpp"
#include <type_traits>
#include "hanime/verified_resource.hpp"
#include <algorithm>
#include <cerrno>
#include <cstring>
#include <fcntl.h>

namespace ime_device {
using namespace hanime;
namespace l2 {
constexpr uint32_t Count=242979, Stride=160, Capacity=4096, MaxFile=((64+Capacity*Stride+511)/512+1)*512;
constexpr uint64_t Bundle=17304919664082782091ULL;
using Bytes=r2::Vector<uint8_t>;
using Text=std::string_view;
uint32_t u32(const uint8_t* b) {
  return b[0]|uint32_t(b[1])<<8|uint32_t(b[2])<<16|uint32_t(b[3])<<24;
}
uint64_t u64(const uint8_t* b) {return u32(b)|(uint64_t(u32(b+4))<<32);}
uint32_t crc(const uint8_t* b,size_t n) {
  uint32_t c=~0u;
  for (size_t i=0;i<n;++i) {
    c^=b[i];
    for (int j=0;j<8;++j) c=(c>>1)^(0xedb88320U&(0u-(c&1)));
  }
  return ~c;
}
bool zero(const uint8_t* p,size_t n) {while(n--) if(*p++)return false;return true;}
void makeSeal(uint8_t* out,const uint8_t* header) {
  memset(out,0,512);
  memcpy(out,"OKR1",4);
  memcpy(out+4,header+16,8);
  memcpy(out+12,header+56,4);
  auto c=crc(out,16);
  for(unsigned i=0;i<4;++i)out[16+i]=uint8_t(c>>(8*i));
}
struct Slot {
  Bytes data;
  bool ready=false,accepted=false;
  uint64_t gen=0,parent=0;
  uint32_t n=0;
  bool parse(uint8_t* seal) {
    if(data.size()<1024 || data.size()>MaxFile)return false;
    auto* b=data.data();
    n=u32(b+12); gen=u64(b+16); parent=u64(b+24);
    auto size=u32(b+8);
    if(memcmp(b,"BGU1",4)||u32(b+4)!=0x00400001||n>Capacity||
       size!=((64+Stride*n+511)/512)*512||size+512!=data.size()||gen<=parent||
       u64(b+32)!=Resources::Namespace||u64(b+40)!=Bundle||u32(b+48)!=0x41335231||
       u32(b+52)!=1||u32(b+60)||!zero(b+64+Stride*n,size-64-Stride*n))return false;
    uint8_t saved[4];memcpy(saved,b+56,4);memset(b+56,0,4);
    auto actual=crc(b,size);memcpy(b+56,saved,4);
    if(actual!=u32(saved))return false;
    accepted=!zero(b+size,512);
    makeSeal(seal,b);
    return ready=!accepted || memcmp(b+size,seal,512)==0;
  }
};
std::string path(int i) {return std::string(r2::WordRoot)+(i?"/B.BGU":"/A.BGU");}
bool readFile(r2::FileOps& io,int i,Bytes& data) {
  struct stat st{};
  auto name=path(i);
  if(io.stat(name,&st)||!S_ISREG(st.st_mode)||st.st_size<1024||st.st_size>MaxFile)return false;
  data.resize(size_t(st.st_size));
  int fd=io.open(name,O_RDONLY);
  if(fd<0)return false;
  bool ok=io.read(fd,data.data(),data.size(),0)==st.st_size;
  return !io.close(fd)&&ok;
}
struct Word {
  StableLexemeKey key;
  char chars[25]{};
  RuntimeLexemeRef ref=0;
  int32_t base=0;
};
struct Code {
  char bytes[49]{};
  bool operator<(const Code& b) const {return strcmp(bytes,b.bytes)<0;}
};
bool project(Text parts,size_t n,Code& full,Code& xh) {
  size_t a=0,b=0;
  for(size_t i=0;i<n;++i) {
    auto split=parts.find(' ');
    if((split==Text::npos)!=(i+1==n))return false;
    auto part=parts.substr(0,split);
    auto s=std::lower_bound(std::begin(spelling),std::end(spelling),part,
        [](const Spelling& p,Text t){return Text(p.syllable)<t;});
    if(s==std::end(spelling)||part!=s->syllable||a+part.size()>48)return false;
    memcpy(full.bytes+a,part.data(),part.size());a+=part.size();
    if(*s->xh){memcpy(xh.bytes+b,s->xh,2);b+=2;}
    if(split!=Text::npos)parts.remove_prefix(split+1);
  }
  if(b!=2*n)xh.bytes[0]=0;
  return true;
}
StableLexemeKey m4(Text word) {
  constexpr Text prefix=R"({"canonical_form_namespace":"zh-Hans","canonical_surface":")";
  constexpr Text suffix=R"(","identity_model":"HANIME_ORTHOGRAPHIC_COMMIT_ENTRY_V1","normalization":"NFC"})";
  Sha256 s;
  for(auto t:{prefix,word,suffix})s.update(t.data(),t.size());
  return {s.final()};
}
bool record(PagedSharedResource& shared,uint32_t ref,RuntimeLexemeInfo& out) {
  SharedReadCursor cursor;
  if(shared.begin_read(SharedRecordKind::Lexeme,ref,&cursor)!=SharedReadStatus::InProgress)return false;
  for(unsigned i=0;i<128;++i) {
    auto r=shared.advance_read(&cursor,Resources::Budget);
    if(r.status==SharedReadStatus::Ready&&shared.result_is_current(r)){out=r.lexeme.identity;return true;}
    if(r.status!=SharedReadStatus::InProgress)break;
  }
  shared.cancel_read(&cursor);
  return false;
}
bool sameDefault(PagedSharedResource& shared,const Word& w) {
  OutputReader reader;
  char names[128],text[64];
  if(reader.begin(shared,shared.activation_handle(),w.ref,w.key,{},names,sizeof(names),text,sizeof(text))
      !=OutputStatus::Pending)return false;
  for(unsigned j=0;j<128;++j) {
    auto out=reader.advance(Resources::Budget);
    if(out.status==OutputStatus::Pending)continue;
    return out.status==OutputStatus::Default&&out.text==w.chars;
  }
  reader.cancel();return false;
}
// In this pinned HSH4 all formal refs ascend strictly by key. The file hint
// is only an insertion position. Both neighbours are authenticated here.
bool resolve(PagedSharedResource& shared,Word& w,uint32_t hint) {
  RuntimeLexemeInfo item{};
  if(!hint||hint>Count+1)return false;
  if(hint>1&&(!record(shared,hint-1,item)||!(item.stable_key<w.key)))return false;
  if(hint<=Count) {
    if(!record(shared,hint,item)||item.stable_key<w.key)return false;
    if(item.stable_key==w.key) {
      w.ref=hint;w.base=item.base_weight;
      return item.kind==LexemeKind::Word&&sameDefault(shared,w);
    }
  }
  return true;
}

// TEST_ONLY. Both the effective score and the scheme component must fit their
// actual domains. Compare the third candidate after exactly three valid choices.
int64_t priced(const RankItem* a,unsigned n,const StableLexemeKey& k,int32_t base) {
  if(!n)return -1;
  if(n<=2)return a[n-1].score-1;
  auto ahead=[&](int64_t x,const RankItem& b){return x>b.score||(x==b.score&&k<b.key);};
  RankRule rule{ARev1PolicyRevision,0};
  int64_t lo=int64_t(base)+INT32_MIN-1,hi=int64_t(base)+INT32_MAX;
  const auto after=rank_score_from_raw(a[2].score,3,rule);
  while(lo<hi){
    auto mid=lo+(hi-lo+1)/2;
    auto score=rank_score_from_raw(mid,0,rule);
    if(after>score||(after==score&&a[2].key<k))lo=mid;else hi=mid-1;
  }
  const auto gap=a[1].score-a[2].score;
  if(gap>1)return std::min(lo,a[2].score+gap/2);
  for(int i=2;i>0;--i){
    auto x=std::max<int64_t>(int64_t(base)+INT32_MIN,a[i].score+(k<a[i].key?0:1));
    if(x<=lo&&!ahead(x,a[i-1]))return x;
  }
  return std::min(lo,a[0].score-(k<a[0].key?1:0));
}
bool price(Resources& r,Text code,const Word& w,int32_t& weight){
  auto index=r.scheme.base_order();if(!index||!r.ready())return false;
  BaseOrderCursor c;
  if(index->begin(code,c)!=BaseOrderStatus::Pending)return false;
  BaseOrderStep step;
  unsigned ticks=0;
  do{step=index->locate(c,Resources::Budget);}while(step.status==BaseOrderStatus::Pending&&++ticks<4096);
  if(step.status!=BaseOrderStatus::Ready&&step.status!=BaseOrderStatus::NotFound)return false;
  if(c.count()&&w.ref<=Count){
    do{step=index->find_member(c,w.ref,Resources::Budget);}while(step.status==BaseOrderStatus::Pending&&++ticks<8192);
    if(step.status==BaseOrderStatus::Ready){
      weight=step.item.scheme_weight;return w.key==step.item.key;
    }
    if(step.status!=BaseOrderStatus::NotFound)return false;
  }
  RankItem a[3];auto n=std::min<uint32_t>(3,c.count());
  for(unsigned i=0;i<n;++i){
    do{step=index->read_item(c,i,Resources::Budget);}while(step.status==BaseOrderStatus::Pending&&++ticks<16384);
    if(step.status!=BaseOrderStatus::Ready)return false;
    a[i]=step.item;
  }
  auto x=priced(a,n,w.key,w.base)-w.base;
  if(x<INT32_MIN||x>INT32_MAX)return false;
  weight=int32_t(x);return true;
}
using Rule=hanime_extension::SchemeRules;
bool activate(Resources& r,Rule dest){
  if(r.rules()!=dest)r.switchScheme(dest);
  for(unsigned n=0;n<200000&&!r.ready()&&r.state()!=ResourceState::Error;++n)r.service();
  return r.ready()&&r.rules()==dest;
}
bool locate(PagedSharedResource& shared,Word& w,uint32_t& hint){
  uint32_t lo=1,hi=Count+1;RuntimeLexemeInfo item;
  while(lo<hi){
    auto mid=(lo+hi)/2;
    if(!record(shared,mid,item))return false;
    if(item.stable_key<w.key)lo=mid+1;else hi=mid;
  }
  hint=lo;return resolve(shared,w,hint);
}
bool legal(Text word,const s3host::FontPort& font){
  if(word.size()<6||word.size()>24||word.size()%3||!is_valid_utf8(word))return false;
  auto q=reinterpret_cast<const uint8_t*>(word.data());
  for(size_t i=0;i<word.size();i+=3,q+=3){
    auto cp=((q[0]&15u)<<12)|((q[1]&63u)<<6)|(q[2]&63u);
    if(q[0]<0xe4||q[0]>0xe9||cp<0x4e00||cp>0x9fff||font.glyph(cp).missing)return false;
  }
  return true;
}
constexpr unsigned Frame=192,LogLimit=65535;
using Block=std::array<uint8_t,Frame>;
void put(uint8_t* p,uint64_t x,unsigned n=4){for(unsigned i=0;i<n;++i)p[i]=uint8_t(x>>(8*i));}
std::string journal(){return std::string(r2::StateRoot)+"/LOCAL.J01";}
Text str(const uint8_t* p,size_t n){return {reinterpret_cast<const char*>(p),n};}
uint32_t hashCode(Text s){return crc(reinterpret_cast<const uint8_t*>(s.data()),s.size());}
using Id=uint16_t;
template<class T>using List=r2::Vector<T>;
// Fingerprints only select rows to read. No membership, scoring, removal,
// overlap, output or learning decision ever trusts a fingerprint.
struct Meta{
  uint32_t hash[3],check,ref;
  int32_t base;
  uint32_t sequence,registration;
  bool overlap,divergent=false;
};
struct Bucket:r2::ExternalObject {List<UserFact> facts;};
struct Fields {
  StableLexemeKey key;
  Text word,py,source;
  int32_t weight[2]{};
  Fields(const uint8_t* b,bool local){
    if(local){
      memcpy(key.bytes.data(),b+40,32);word=str(b+72,b[25]);py=str(b+96,b[26]);
      source="local";weight[0]=int32_t(u32(b+32));weight[1]=int32_t(u32(b+36));
    }else{
      memcpy(key.bytes.data(),b,32);word=str(b+44,b[40]);py=str(b+68,b[41]);source=str(b+123,b[42]);
    }
  }
};
bool clearVotes(LearningTrial* l,const StableLexemeKey& k){
  if(!l||!l->ready()||l->resetBusy())return false;
  auto failures=l->files().io.errors;
  auto flush=[&](){
    for(unsigned i=0;i<200000&&l->ready()&&l->hasWork();++i)l->service(false);
    if(!l->ready()||l->hasWork())return false;
    auto h=l->counts()->health();
    return l->files().io.errors==failures&&h.write_health==StateStatus::Ready&&!h.dirty&&!h.reserved&&!h.intent_pending&&!h.frozen_write&&!h.batches_pending;
  };
  if(!flush()||l->beginReset(k)!=CountResetStatus::Pending)return false;
  for(unsigned i=0;i<20000&&l->resetBusy();++i)l->service(false);
  auto result=l->resetResult();l->acknowledgeReset();
  return (result==CountResetStatus::Changed||result==CountResetStatus::AlreadyZero)&&flush();
}
} // namespace l2
using namespace l2;

struct ColdWords::View final:UserLexicon,r2::ExternalObject {
  uint64_t gen;
  void publish(std::shared_ptr<const void> next){edition=std::move(next);}
  int slot;
  bool active=true;
  mutable bool fault=false;
  SharedActivationHandle handle;
  r2::FileOps io;
  List<Meta> index;
  List<Id> sorted[3],recent,freeIds;
  List<StableLexemeKey> masked;
  size_t pc=0,unique=0,hiddenSystem=0;
  uint32_t tail=0,chain=0,extent=0,tailParent=0;
  // Derived from the pinned CSR at mutation or replay, never on a keypress.
  struct Affected {uint32_t scope,ref;};
  Resources& resources;
  List<Affected> affected;
  bool incomplete=false;
  StableLexemeKey pending{};
  mutable uint64_t calls=0,bytesRead=0;
  mutable char value[25]{};
  mutable std::shared_ptr<Bucket> hot;
  mutable Code hotCode;
  mutable int hotScheme=-1;
  mutable uint8_t cache[6*Frame]{};
  mutable int cached=-1;
  mutable unsigned first=0,span=0;
  View(Resources& r,const Slot& s,int which):gen(s.gen),slot(which),handle(r.shared.activation_handle()),io(r.mount()),pc(s.n),resources(r){
    reserve(pc);
  }
  void reserve(size_t n){
    if(n<=index.capacity())return;
    // While replaying a historic sequence against a larger *new* PC slot,
    // deleted rows can transiently exceed the final combined test envelope.
    auto ceiling=n>Capacity?pc+Capacity:size_t(Capacity);
    n=std::min<size_t>(ceiling,std::max(n,index.capacity()+index.capacity()/2+8));
    for(auto& col:sorted)col.reserve(n);
    freeIds.reserve(n-pc);recent.reserve(n-pc);index.reserve(n);
  }
  size_t bytes() const {
    return sizeof(*this)+affected.capacity()*sizeof(Affected)+index.capacity()*sizeof(Meta)+masked.capacity()*sizeof(StableLexemeKey)+
      (sorted[0].capacity()+sorted[1].capacity()+sorted[2].capacity()+recent.capacity()+freeIds.capacity())*sizeof(Id)+
      (hot?sizeof(Bucket)+hot->facts.capacity()*sizeof(UserFact):0);
  }
  RankItem* allocate_replay(size_t n) const override {
    static_assert(std::is_trivially_destructible<RankItem>::value,"explicit destructors required");
    if(n>512||!active)return nullptr;
    auto p=static_cast<RankItem*>(draftor::memory::allocate(n*sizeof(RankItem)));
    if(p)for(size_t i=0;i<n;++i)::new(p+i)RankItem;
    return p;
  }
  void free_replay(RankItem* p) const override {draftor::memory::release(p);}
  bool current(const PagedSharedResource& r) const override {return active&&!fault&&io.current()&&r.activation_is_current(handle);}
  bool filtered() const override {return hiddenSystem!=0;}
  bool filtered_range(Text scheme,uint32_t start)const override {
    if(!hiddenSystem)return false;
    if(incomplete)return true;
    const unsigned sid=scheme=="xiaohe"?0:scheme=="full_pinyin"?1:2;
    if(sid>=2||start>=r1::BitmapCounts[sid])return true;
    const auto scope=(sid<<30)|start;
    auto it=std::lower_bound(affected.begin(),affected.end(),scope,
      [](const Affected& a,uint32_t s){return a.scope<s;});
    return it!=affected.end()&&it->scope==scope;
  }
  // Mirror PersonalIndex::add_step's verified, namespace-bound relation reader.
  // Each formal ref is resolved against HSH4 before entering this function.
  [[gnu::noinline]] bool indexRemoval(uint32_t ref){
    if(!ref||ref>Count||!resources.shared.verified_release()||
       resources.shared.verified_release()->file_sha256!=r1::relation_pin.required_shared_sha256)return false;
    auto data=std::make_shared<TfReader>(resources.mount(),std::string(R2_RELATION_ROOT)+"/relations.bgr",0);
    auto proof=std::make_shared<TfReader>(resources.mount(),std::string(R2_RELATION_ROOT)+"/relations.hnv",0);
    if(!data->valid()||!proof->valid())return false;
    VerifiedResourceReader reader(data,proof,r1::relation_pin,VerifiedResourceConfig{4,8,1024});
    if(!reader.prepare_bootstrap())return false;
    ResourceReadContext context{std::make_shared<const int>(0),1};
    auto readPart=[&](size_t off,void* ptr,size_t n){
      for(unsigned i=0;i<128;++i){
        auto s=ptr?reader.read_budgeted(off,ptr,n,{1,1024,1024},context):reader.advance_bootstrap({1,1024,1024});
        if(s.status!=ResourceReadStatus::Pending)return s.status==ResourceReadStatus::Ready;
      }
      return false;
    };
    uint8_t pair[8];
    if(!readPart(0,nullptr,0)||!reader.read(0,pair,6)||memcmp(pair,"BGR301",6)||
       !readPart(1024+4*(ref-1),pair,8))return false;
    const auto first=u32(pair),last=u32(pair+4);
    if(last<first||last>326795||last-first>64)return false;
    Bytes edges((last-first)*8);
    if(!edges.empty()&&!readPart(1024+4*(Count+1)+8*first,edges.data(),edges.size()))return false;
    for(size_t j=0;j<edges.size();j+=8){
      auto scope=u32(edges.data()+j),sid=scope>>30,pos=u32(edges.data()+j+4);
      if(sid>=3||pos>=r1::BitmapCounts[sid]||(scope&0x3fffffff)>pos)return false;
      if(sid<2){
        auto at=std::lower_bound(affected.begin(),affected.end(),scope,
          [](const Affected& a,uint32_t s){return a.scope<s;});
        affected.insert(at,{scope,ref});
      }
    }
    return true;
  }
  void unmaskRef(uint32_t ref){
    affected.erase(std::remove_if(affected.begin(),affected.end(),
      [ref](const Affected& a){return a.ref==ref;}),affected.end());
    if(!--hiddenSystem)incomplete=false;
  }
  bool hidden(const StableLexemeKey& k) const override {return std::binary_search(masked.begin(),masked.end(),k);}
  bool read(const std::string& file,uint8_t* dst,size_t n,size_t off) const {
    int fd=io.open(file,O_RDONLY);if(fd<0)return false;
    ++calls;bytesRead+=n;bool ok=io.read(fd,dst,n,off)==ssize_t(n);
    return !io.close(fd)&&ok;
  }
  const uint8_t* fetch(Id i) const {
    const auto& m=index[i];bool local=i>=pc;
    unsigned k=local?m.sequence-1:i,width=local?Frame:Stride;
    if(cached!=int(local)||k<first||k>=first+span){
      cached=-1;first=k/6*6;span=std::min<uint32_t>(6,(local?tail:unsigned(pc))-first);
      if(!read(local?journal():path(slot),cache,span*width,(local?0:64)+width*first)){
        fault=true;return nullptr;
      }
      cached=int(local);
    }
    auto row=cache+width*(k-first);
    if(crc(row,local?184:Stride)!=m.check){fault=true;return nullptr;}
    return row;
  }
  auto lower(unsigned col,uint32_t h) const {
    auto& v=sorted[col];
    return std::lower_bound(v.begin(),v.end(),h,[&](Id i,uint32_t x){return index[i].hash[col]<x;});
  }
  int match(const StableLexemeKey& k,bool local) const {
    auto h=u32(k.bytes.data());
    for(auto j=lower(2,h);j!=sorted[2].end()&&index[*j].hash[2]==h;++j){
      if((*j>=pc)!=local)continue;
      auto b=fetch(*j);if(!b)return -1;
      if(Fields(b,local).key==k)return *j;
    }
    return -1;
  }
  Text text(RuntimeLexemeRef ref,const StableLexemeKey& key) const override {
    if(!active||fault||ref<=Count||hidden(key))return {};
    auto i=match(key,true);
    if(i<0)i=match(key,false);
    if(i<0||fault||index[i].ref!=ref)return {};
    auto b=fetch(i);if(!b)return {};
    auto w=Fields(b,size_t(i)>=pc).word;memcpy(value,w.data(),w.size());value[w.size()]=0;
    return {value,w.size()};
  }
  UserRange lookup(Text scheme,Text code) const override {
    if(!active||fault)return {nullptr,0,{},true};
    if((scheme!="full_pinyin"&&scheme!="xiaohe")||code.empty()||code.size()>48)return {};
    int col=scheme=="xiaohe";
    if(hot&&hotScheme==col&&code==hotCode.bytes)return {hot->facts.data(),hot->facts.size(),hot};
    try{
      auto h=hashCode(code);auto start=lower(col,h),end=start;
      while(end!=sorted[col].end()&&index[*end].hash[col]==h)++end;
      if(start==end)return {};
      auto next=std::shared_ptr<Bucket>(new Bucket);
      auto& v=next->facts;v.reserve(end-start);
      for(auto j=start;j!=end;++j){
        Id i=*j;auto b=fetch(i);if(!b)return {nullptr,0,{},true};
        Fields f(b,i>=pc);Code a,d;
        if(hidden(f.key)||!project(f.py,f.word.size()/3,a,d)||code!=(col?d.bytes:a.bytes))continue;
        v.push_back({f.key,index[i].ref,index[i].base,f.weight[col],i>=pc});
      }
      std::sort(v.begin(),v.end(),[](const UserFact& x,const UserFact& y){
        return x.key==y.key?x.local>y.local:x.key<y.key;
      });
      v.erase(std::unique(v.begin(),v.end(),[](auto& x,auto& y){return x.key==y.key;}),v.end());
      hot=next;hotCode={};memcpy(hotCode.bytes,code.data(),code.size());hotScheme=col;
      return {v.data(),v.size(),hot};
    }catch(const std::bad_alloc&){fault=true;return {nullptr,0,{},true};}
  }
  bool add(PagedSharedResource& shared,const s3host::FontPort& font,const Slot& s,size_t i){
    auto b=s.data.data()+64+i*Stride;
    unsigned a=b[40],p=b[41],c=b[42];
    if(!u32(b+36)||a<6||a>24||a%3||!p||p>55||!c||c>32||b[43]||
       !zero(b+44+a,24-a)||!zero(b+68+p,55-p)||!zero(b+123+c,37-c))return false;
    Fields f(b,false);Code x,y;
    if(!legal(f.word,font)||m4(f.word)!=f.key||!project(f.py,a/3,x,y))return false;
    for(char ch:f.source)if(!(ch>='a'&&ch<='z')&&!(ch>='A'&&ch<='Z')&&!(ch>='0'&&ch<='9')
                           &&ch!='.'&&ch!='_'&&ch!='-')return false;
    Word w;w.key=f.key;
    if(i){
      Fields prev(b-Stride,false);
      if(f.word<prev.word||(f.word==prev.word&&(f.py<prev.py||(f.py==prev.py&&f.source<=prev.source))))return false;
      if(f.word==prev.word){
        if(u32(b+32)!=u32(b-Stride+32)||f.key!=prev.key)return false;
        w.ref=index.back().ref;w.base=index.back().base;
      }
    }
    if(!w.ref){
      w.ref=Count+(++unique);memcpy(w.chars,f.word.data(),a);
      if(!resolve(shared,w,u32(b+32)))return false;
    }
    index.push_back({{hashCode(x.bytes),hashCode(y.bytes),u32(b)},crc(b,Stride),w.ref,w.base,0,uint32_t(i+1),false});
    return true;
  }
  bool sealIndex(const Slot& s){
    for(auto& v:sorted)for(unsigned i=0;i<pc;++i)v.push_back(i);
    // Independent spelling order cannot hide duplicate (identity, source) pairs.
    auto row=[&](Id i){return Fields(s.data.data()+64+i*Stride,false);};
    auto& ids=sorted[2];
    std::sort(ids.begin(),ids.end(),[&](Id i,Id j){
      auto a=row(i),b=row(j);return a.key==b.key?a.source<b.source:a.key<b.key;
    });
    for(size_t i=1;i<ids.size();++i){
      auto a=row(ids[i-1]),b=row(ids[i]);
      if(a.key==b.key&&(a.word!=b.word||a.source==b.source))return false;
    }
    for(unsigned c=0;c<3;++c)std::sort(sorted[c].begin(),sorted[c].end(),[&](Id i,Id j){
      auto a=index[i].hash[c],b=index[j].hash[c];return a==b?i<j:a<b;
    });
    return true;
  }
  void unindex(Id i){
    for(unsigned c=0;c<3;++c){
      auto it=lower(c,index[i].hash[c]);while(*it!=i)++it;sorted[c].erase(it);
    }
    recent.erase(std::find(recent.begin(),recent.end(),i));
  }
  // Only touch the exact SLK1 group when a local registration changes.
  // Each source keeps its own pronunciation; two projections must match
  // before the UI can claim precedence for the whole registration.
  bool pairRows(const Word& w,const Code& f,const Code& d,bool add,bool& different){
    auto h=u32(w.key.bytes.data());
    for(auto j=lower(2,h);j!=sorted[2].end()&&index[*j].hash[2]==h;++j){
      if(*j>=pc)continue;
      auto b=fetch(*j);if(!b)return false;
      Fields row(b,false);if(row.key!=w.key)continue;
      Code a,x;if(!project(row.py,row.word.size()/3,a,x))return false;
      auto& m=index[*j];m.overlap=add;
      m.divergent=add&&(strcmp(f.bytes,a.bytes)||strcmp(d.bytes,x.bytes));
      different|=m.divergent;
    }
    return true;
  }
  bool apply(const uint8_t* b,const Word& w,const Code& f,const Code& d,int prev,int imported){
    auto op=b[24];auto pos=std::lower_bound(masked.begin(),masked.end(),w.key);
    bool blocked=pos!=masked.end()&&*pos==w.key;
    bool different=false;
    if(imported>=0&&op!='Z'&&!pairRows(w,f,d,op=='A',different))return false;
    if(op=='D'){
      if(blocked)return false;
      if(prev>=0){unindex(prev);freeIds.push_back(prev);}
      masked.insert(pos,w.key);
      if(w.ref<=Count){
        ++hiddenSystem;
        try{if(!incomplete&&!indexRemoval(w.ref))incomplete=true;}
        catch(const std::bad_alloc&){incomplete=true;}
      }
      pending=w.key;
    }else if(op=='A'){
      if(!pending.empty()||(prev<0&&recent.size()>=Capacity))return false;
      if(blocked){masked.erase(pos);if(w.ref<=Count)unmaskRef(w.ref);}
      Id i;
      if(prev>=0){i=prev;unindex(i);}
      else if(!freeIds.empty()){i=freeIds.back();freeIds.pop_back();}
      else{i=index.size();index.push_back({});}
      index[i]={{hashCode(f.bytes),hashCode(d.bytes),u32(b+40)},u32(b+184),w.ref,w.base,u32(b+4),u32(b+152),imported>=0,different};
      for(unsigned c=0;c<3;++c)sorted[c].insert(lower(c,index[i].hash[c]),i);
      recent.insert(recent.begin(),i);
    }else if(op=='Z'&&pending==w.key&&blocked)pending={};else return false;
    ++tail;tailParent=chain;chain=u32(b+184);cached=-1;hot.reset();return true;
  }
  static bool validFrame(const uint8_t* b,uint32_t seq,uint32_t parent){
    return !memcmp(b,"BJL1",4)&&u32(b+4)==seq&&u64(b+8)==Bundle&&
      u64(b+16)==Resources::Namespace&&u32(b+156)==0x41335231&&u32(b+160)==parent&&
      crc(b,184)==u32(b+184)&&!memcmp(b+188,"END1",4)&&b[25]<=24&&b[26]<=55&&!b[27]&&zero(b+164,20);
  }
  bool currentTail(const Block& b)const{
    return tail&&u32(b.data()+184)==chain&&validFrame(b.data(),tail,tailParent);
  }
  // A partial last frame never commits. A full broken frame fails closed.
  bool load(Resources& r,const s3host::FontPort& font){
    auto name=journal();
    if(!tail){
      struct stat st{};
      if(io.stat(name,&st))return errno==ENOENT;
      if(!S_ISREG(st.st_mode)||st.st_size<0||uint64_t(st.st_size)>LogLimit*Frame)return false;
      extent=st.st_size;
    }
    // One frame per service turn; never dispatch keystrokes against partial replay.
    unsigned j=tail;
    if(j<extent/Frame){
      Block rec;auto b=rec.data();
      if(!read(name,b,Frame,j*Frame)||!validFrame(b,j+1,chain))return false;
      Fields row(b,true);Word w;w.key=m4(row.word);
      if(w.key!=row.key||!legal(row.word,font)||(!pending.empty()&&b[24]!='Z'))return false;
      memcpy(w.chars,row.word.data(),row.word.size());
      int prev=match(w.key,true),imported=match(w.key,false);
      if(fault)return false;
      Code x,y;
      w.ref=imported>=0?index[imported].ref:Count+pc+u32(b+152);
      if(b[24]=='Z'){
        if(pending.empty())return false;
      }else if(!resolve(r.shared,w,u32(b+28)))return false;
      if(b[24]=='A'){
        if(!project(row.py,row.word.size()/3,x,y)||u32(b+152)!=(prev<0?j+1:index[prev].registration))return false;
        if(prev<0&&recent.size()>=Capacity)return false;
        if(prev<0)reserve(pc+recent.size()+1);
      }
      if(!apply(b,w,x,y,prev,imported))return false;
    }
    return true;
  }
  Block frame(char op,const Word& w,uint32_t hint,Text py={},int32_t f=0,int32_t xh=0,uint32_t id=0) const {
    Block out{};auto b=out.data();memcpy(b,"BJL1",4);
    put(b+4,tail+1);put(b+8,Bundle,8);put(b+16,Resources::Namespace,8);
    b[24]=op;b[25]=strlen(w.chars);b[26]=py.size();
    put(b+28,hint);put(b+32,f);put(b+36,xh);memcpy(b+40,w.key.bytes.data(),32);
    memcpy(b+72,w.chars,b[25]);if(!py.empty())memcpy(b+96,py.data(),py.size());
    put(b+152,id);put(b+156,0x41335231);put(b+160,chain);
    put(b+184,crc(b,184));memcpy(b+188,"END1",4);return out;
  }
  bool append(const Block& b){
    auto name=journal();auto off=tail*Frame;struct stat st{};
    if(tail>=LogLimit)return false;
    int fd=io.open(name,O_RDWR|(extent?0:O_CREAT));if(fd<0)return false;
    Block test;
    bool ok=!io.size(fd,&st)&&st.st_size==extent;
    if(ok&&tail)ok=io.read(fd,test.data(),Frame,off-Frame)==Frame&&currentTail(test);
    if(ok)ok=io.write(fd,b.data(),Frame,off)==Frame&&io.sync(fd)==0;
    if(io.close(fd)||!ok)return false;
    extent=off+Frame;
    return read(name,test.data(),Frame,off)&&test==b;
  }
};
struct ColdWords::Boot:r2::ExternalObject {
  r2::FileOps io;
  Slot slot[3];
  uint8_t seal[512];
  int index[2]{-1,-1},which=0;
  size_t row=0;
  bool bad=false,indexed=false;
  uint8_t compare[1024];
  std::unique_ptr<View> building;
  explicit Boot(Resources& r):io(r.mount()){}
  size_t bytes()const{return sizeof(*this)+slot[0].data.capacity()+slot[1].data.capacity()+
    (building?building->bytes():0);}
  bool equals(int i){
    auto& data=slot[i].data;
    auto fd=io.open(path(i),O_RDONLY);if(fd<0)return false;
    struct stat st{};
    bool ok=!io.size(fd,&st)&&st.st_size==off_t(data.size());
    for(size_t off=0;ok&&off<data.size();off+=sizeof compare){
      size_t n=std::min(sizeof compare,data.size()-off);
      ok=io.read(fd,compare,n,off)==ssize_t(n)&&!memcmp(compare,data.data()+off,n);
    }
    return !io.close(fd)&&ok;
  }
  bool confirm(int i) {
    auto& data=slot[i].data;
    auto off=data.size()-512;
    makeSeal(seal,data.data());
    if(!equals(i))return false;
    auto name=path(i);
    int fd=io.open(name,O_RDWR);
    if(fd<0)return false;
    bool ok=io.write(fd,seal,512,off)==512&&io.sync(fd)==0;
    if(io.close(fd)||!ok)return false;
    memcpy(data.data()+off,seal,512);
    return equals(i);
  }
};

// Compile-time ABI evidence, extracted from the S3 object, never logged.
extern "C" __attribute__((used)) const uint32_t s3_l2_abi[]={
  sizeof(ColdWords),sizeof(ColdWords::Boot),sizeof(ColdWords::View),sizeof(Word),
  sizeof(Meta),sizeof(UserFact),sizeof(RankItem),sizeof(OutputReader),sizeof(StableLexemeKey)
};
ColdWords::ColdWords()=default;
ColdWords::~ColdWords()=default;
size_t ColdWords::resident()const{return live_?live_->bytes():0;}
uint64_t ColdWords::generation()const{return live_?live_->gen:0;}
const UserLexicon* ColdWords::view()const{return live_&&(!live_->sorted[2].empty()||!live_->masked.empty()||live_->fault)?live_.get():nullptr;}
std::shared_ptr<const void> ColdWords::edition()const{
  return live_&&live_->current(live_->resources.shared)?live_->identity:nullptr;
}
void ColdWords::retire(){if(live_)live_->active=false;}
void ColdWords::finish(const char* message){
  message_=message;boot_.reset();
  if(!live_)uncertain_=true;
  else if(!live_->pending.empty())beginRemoval();
}
void ColdWords::start(Resources& r) {
  if(started_)return;
  started_=true;
  try {
    r2::FileOps io(r.mount());struct stat st{};
    for(int i=0;i<2;++i) {
      if(io.stat(path(i),&st)) {if(errno!=ENOENT)message_="Words read error";continue;}
      if(!boot_)boot_=std::make_unique<Boot>(r);
      auto& b=*boot_;
      if(!readFile(io,i,b.slot[i].data)||!b.slot[i].parse(b.seal))b.bad=true;
    }
    if(!boot_)boot_=std::make_unique<Boot>(r);
    auto& b=*boot_;
    if(*message_)b.bad=true;
    auto& a=b.slot[0];auto& z=b.slot[1];
    if(a.ready&&z.ready&&a.gen==z.gen) {
      if(a.accepted!=z.accepted){
        // An unaccepted fork can never displace the one proven old copy.
        b.bad=true;
        if(a.accepted)z.ready=false;else a.ready=false;
      } else {
        if(a.data!=z.data||!a.accepted){a.ready=z.ready=false;b.bad=true;}
        z.ready=false;
      }
    }
    if(a.ready&&z.ready&&!a.accepted&&!z.accepted){a.ready=z.ready=false;b.bad=true;}
    for(int i=0;i<2;++i)if(b.slot[i].ready) {
      auto& other=b.slot[1-i];
      if(!other.ready)b.index[0]=i;
      else if(!b.slot[i].accepted || (other.accepted&&b.slot[i].gen<other.gen))b.index[1]=i;
      else b.index[0]=i;
    }
    peak_=b.bytes();
    b.slot[2].accepted=true;
    if(b.index[0]<0)b.index[0]=2;
    else if(!b.slot[b.index[0]].accepted){
      // Even a conflicting first draft must leave the local-only view intact.
      b.index[1]=b.index[0];b.index[0]=2;
    }
    if(r.state()==ResourceState::Dormant)r.start(r.rules());
  } catch(const std::bad_alloc&){finish("Words memory error");}
}
void ColdWords::step(Resources& r,const s3host::FontPort& font) {
  if(!boot_||!r.ready())return;
  auto& b=*boot_;
  auto& shared=r.shared;
  if(shared.info().registry_namespace!=Resources::Namespace||shared.info().shared_bundle_id!=Bundle||
     shared.info().sections[0].count!=Count||!b.io.current()){finish("Words pairing error");return;}
  const int i=b.index[b.which];auto& s=b.slot[i];
  try {
    if(!s.accepted&&(b.bad||s.parent!=generation()||s.gen<=generation())) {
      finish("Words pending conflict");return;
    }
    if(!b.building)b.building=std::make_unique<View>(r,s,i);
    peak_=std::max(peak_,resident()+b.bytes());
    bool ok=b.building->current(shared);
    if(ok&&b.row<s.n) {
      ok=b.building->add(shared,font,s,b.row++);
      if(ok)return; // yield between contributions
    }
    if(ok&&!b.indexed)ok=b.indexed=b.building->sealIndex(s);
    if(ok)ok=b.building->load(r,font);
    if(ok&&b.building->tail<b.building->extent/Frame)return;
    if(ok)ok=b.building->recent.size()+b.building->pc<=Capacity;
    peak_=std::max(peak_,resident()+b.bytes());
    if(ok&&!s.accepted) {
      uncertain_=true;
      if(!b.confirm(i)){finish("Words save uncertain");return;}
      uncertain_=false;
    }
    if(ok)live_=std::move(b.building);
    else {b.building.reset();b.bad=true;}
    if(b.which==0&&b.index[1]>=0&&(!ok||!b.slot[b.index[1]].accepted)) {
      Bytes().swap(s.data);++b.which;b.row=0;b.indexed=false;return;
    }
    if(!ok&&!live_&&i!=2){b.index[1]=2;b.which=1;b.row=0;b.indexed=false;return;}
    if(!live_){uncertain_=true;finish("Local data invalid");return;}
    finish(b.bad?"Words invalid, fallback":!s.accepted?"Words accepted":"");
  } catch(const std::bad_alloc&){finish("Words memory error");}
}

static bool readingMatches(const Registration& row,Text code,bool isXh){
  Code f,d;return project(row.reading,strlen(row.word)/3,f,d)&&code==(isXh?d.bytes:f.bytes);
}
bool ColdWords::describe(Text word,Text code,bool isXh,Registration& out)const{
  Registration matchRow;
  auto key=m4(word);
  const bool registered=find(word,matchRow);
  if(registered&&readingMatches(matchRow,code,isXh)){out=matchRow;return true;}
  const bool local=registered&&matchRow.local;
  const bool pc=registered&&(!local||matchRow.alsoPc);
  if(live_){
    auto& v=*live_;auto h=u32(key.bytes.data());
    for(auto p=v.lower(2,h);p!=v.sorted[2].end()&&v.index[*p].hash[2]==h;++p){
      if(*p<v.pc&&get(v.recent.size()+*p,matchRow)&&word==matchRow.word&&readingMatches(matchRow,code,isXh)){
        out=matchRow;return true;
      }
    }
  }
  if(word.size()>24)return false;
  // This code is from the system. An unmatched user pronunciation is
  // still affected by a whole-word removal and must be disclosed.
  if(live_&&live_->fault)return false;
  out={};out.formal=true;out.alsoLocal=local;out.alsoPc=pc;
  memcpy(out.word,word.data(),word.size());
  // A scheme code can be ambiguous. Never invent a reading from the surface.
  if(isXh&&code.size()*3==word.size()*2){
    size_t pos=0;
    for(size_t j=0;j<code.size();j+=2){
      const char* pick=nullptr;
      for(auto& part:spelling)if(code.substr(j,2)==part.xh){
        if(pick){pick=nullptr;break;}
        pick=part.syllable;
      }
      if(!pick){pos=0;break;}
      if(pos)out.reading[pos++]=' ';
      auto len=strlen(pick);memcpy(out.reading+pos,pick,len);pos+=len;
    }
    out.reading[pos]=0;if(pos)return true;
  }
  if(code.size()>=sizeof out.reading)return false;
  memcpy(out.reading,code.data(),code.size());out.reading[code.size()]=0;return true;
}
size_t ColdWords::registrations() const{return live_?live_->pc+live_->recent.size():0;}
uint64_t ColdWords::reads() const{return live_?live_->calls:0;}
uint64_t ColdWords::readBytes() const{return live_?live_->bytesRead:0;}
bool ColdWords::removed(const StableLexemeKey& k) const{return live_&&live_->hidden(k);}
bool ColdWords::get(size_t n,Registration& out) const{
  if(!live_||n>=registrations()||!live_->active||live_->fault)return false;
  auto& v=*live_;bool local=n<v.recent.size();Id i=local?v.recent[n]:n-v.recent.size();
  auto b=v.fetch(i);if(!b)return false;
  Fields f(b,local);out={};out.local=local;out.id=v.index[i].registration;
  out.alsoPc=local&&v.index[i].overlap;out.alsoLocal=!local&&v.index[i].overlap;
  out.divergent=v.index[i].divergent;out.formal=v.index[i].ref<=Count;out.removed=v.hidden(f.key);
  out.package=local?0:v.gen;memcpy(out.word,f.word.data(),f.word.size());
  memcpy(out.reading,f.py.data(),f.py.size());memcpy(out.source,f.source.data(),f.source.size());return true;
}
bool ColdWords::find(Text word,Registration& out) const{
  if(!live_)return false;
  auto k=m4(word);auto& v=*live_;int i=v.match(k,true);
  if(i>=0)return get(std::find(v.recent.begin(),v.recent.end(),i)-v.recent.begin(),out)&&word==out.word;
  i=v.match(k,false);return i>=0&&get(v.recent.size()+i,out)&&word==out.word;
}
const char* ColdWords::prefill(unsigned cp){
  if(cp<0x4e00||cp>0x9fff)return "";
  auto n=readingIndex[cp-0x4e00];return n?spelling[n-1].syllable:"";
}
StableLexemeKey ColdWords::keyFor(Text s){return m4(s);}
bool ColdWords::spell(Text s){Code x,y;return project(s,1,x,y);}
bool ColdWords::projectCode(Text s,size_t n,char* f,char* d){
  Code x,y;if(n>8||n<2||!project(s,n,x,y))return false;
  strcpy(f,x.bytes);strcpy(d,y.bytes);return true;
}
// D is already durable and masked. Only the established LearningTrial owner
// advances its Count read and StateV3 writes, under ordinary scheduling budgets.
// No failed I/O is retried in this session. Reopen resolves the journal once.
void ColdWords::beginRemoval(){
  recovery_=Recovery::Wait;uncertain_=true;message_="正在清票";
}
void ColdWords::serviceRemoval(LearningTrial* l){
  if(!recovering())return;
  auto fail=[&](){message_="清票待恢复，请重开";recovery_=Recovery::Idle;};
  if(!l||!l->ready()||!live_||live_->pending.empty()){fail();return;}
  auto& v=*live_;
  if(recovery_==Recovery::Wait){
    if(l->hasWork())return;
    errors_=l->files().io.errors;
    if(l->beginReset(v.pending)!=CountResetStatus::Pending){fail();return;}
    recovery_=Recovery::Counting;return;
  }
  if(recovery_==Recovery::Counting){
    if(l->resetBusy())return;
    auto result=l->resetResult();l->acknowledgeReset();
    if(result!=CountResetStatus::Changed&&result!=CountResetStatus::AlreadyZero){fail();return;}
    recovery_=Recovery::Drain;
  }
  if(l->hasWork())return;
  auto h=l->health();
  if(errors_!=l->files().io.errors||h.dirty||h.reserved||h.intent_pending||h.frozen_write||h.batches_pending||
     h.write_health!=StateStatus::Ready){fail();return;}
  try{
    Block d;
    if(!v.tail||!v.read(journal(),d.data(),Frame,(v.tail-1)*Frame)||!v.currentTail(d)||
       d[24]!='D'||d[25]>24||memcmp(d.data()+40,v.pending.bytes.data(),32)){fail();return;}
    Word w;w.key=v.pending;memcpy(w.chars,d.data()+72,d[25]);
    auto z=v.frame('Z',w,0);
    if(!v.append(z)||!v.apply(z.data(),w,{},{},-1,-1)){fail();return;}
    recovery_=Recovery::Idle;uncertain_=false;message_="已移出并清票";
  }catch(const std::bad_alloc&){fail();}
}
bool ColdWords::collect(Resources& r,const s3host::FontPort& font,LearningTrial* l,Text word,Text py){
  return change(r,font,l,word,py,nullptr);
}
bool ColdWords::erase(Resources& r,const s3host::FontPort& font,LearningTrial* l,Text word,const StableLexemeKey& k){
  return change(r,font,l,word,{},&k);
}
bool ColdWords::change(Resources& r,const s3host::FontPort& font,LearningTrial* l,Text word,Text py,const StableLexemeKey* remove){
  auto fail=[&](const char* text){message_=text;return false;};
  if(uncertain_||boot_||!live_||!r.ready()||!live_->current(r.shared))return fail("词库未就绪");
  auto& v=*live_;
  auto original=r.rules();
  try{
    if(!legal(word,font)||py.size()>55)return fail("请选二至八个汉字");
    Word w;w.key=m4(word);memcpy(w.chars,word.data(),word.size());
    int prev=v.match(w.key,true),pc=v.match(w.key,false);
    if(v.fault)return fail("词库读取失败");
    if(remove){
      if(*remove!=w.key||v.hidden(w.key)||!l||!l->ready())return fail("移出条件已变");
      v.masked.reserve(v.masked.size()+1);
    }else if(prev<0&&registrations()>=Capacity)return fail("试验容量已满");
    if(v.tail+(remove?2:1)>LogLimit)return fail("记录已满");
    if(prev>=0&&!remove){
      auto old=v.fetch(prev);if(!old)return fail("词库读取失败");
      if(Fields(old,true).py==py){message_="本机已收录";return true;}
    }
    Code x,y;
    if(!remove&&!project(py,word.size()/3,x,y))return fail("请逐字核对读音");
    uint32_t hint=0,id=prev<0?v.tail+1:v.index[prev].registration;
    w.ref=pc<0?Count+v.pc+id:v.index[pc].ref;
    if(!locate(r.shared,w,hint))return fail("身份核验失败");
    int32_t f=0,d=0;
    if(!remove){
      if(v.hidden(w.key)&&!clearVotes(l,w.key))return fail("旧票尚未清除");
      if(prev<0)v.reserve(registrations()+1);
      auto full=[&]{return activate(r,Rule::FullPinyin)&&price(r,x.bytes,w,f);};
      auto xh=[&]{return !*y.bytes||(activate(r,Rule::R1Xiaohe)&&price(r,y.bytes,w,d));};
      bool ok=original==Rule::R1Xiaohe?(full()&&xh()):(xh()&&full());
      if(!activate(r,original)||!ok||!v.current(r.shared))return fail("定分未通过");
    }
    auto next=std::make_shared<char>(0);
    auto b=v.frame(remove?'D':'A',w,hint,py,f,d,id);
    uncertain_=true;
    if(!v.append(b))return fail("保存未确认，请重开");
    if(!v.apply(b.data(),w,x,y,prev,pc))return fail("请重开核对");
    v.publish(next);
    peak_=std::max(peak_,v.bytes());
    if(remove){beginRemoval();return true;}
    uncertain_=false;message_=prev>=0?"读音已修改":"已收入本机";return true;
  }catch(const std::bad_alloc&){
    if(r.rules()!=original)activate(r,original);
    return fail(uncertain_?"请重开核对":"词库内存不足");
  }
}
} // namespace ime_device
#endif
