// SPDX-License-Identifier: Apache-2.0
// Waveshare ON R1, 2026-12-25. Owned only while the daily lifecycle is Opening.
#pragma once
#include "learning_trial.hpp"
#include "bitmap_dimensions.hpp"
#include "relation_pin.hpp"
#include <dirent.h>
#include <fcntl.h>
#include <cerrno>
#include <cstring>
#include <strings.h>
#include <unistd.h>
#include <algorithm>

namespace ime_device {
class LearningInheritance final:public r2::ExternalObject {
 public:
 enum class Result {Pending,Existing,Fresh,Imported,CountsOnly,Blocked};
 private:
 using Digest=hanime::Sha256Digest;
 using Status=hanime::StateStatus;
 using FileResult=hanime::FileResult;
 // The manifest describes bytes, never votes. Entries A, B, optional index.
 struct Tag {
  char magic[16]="Draftor-I31-R1";
  std::array<Digest,3> bytes{};
  Digest seal{};
  Digest checksum()const{return hanime::sha256(this,offsetof(Tag,seal));}
  bool valid()const{
   const Tag blank;
   return !memcmp(magic,blank.magic,sizeof magic)&&bytes[0]!=Digest{}&&bytes[1]!=Digest{}&&seal==checksum();
  }
 };
 static_assert(sizeof(Tag)==144);
 static constexpr const char* names[]={"a.hns","b.hns","a.hns.relations","a.hns.relations.pending",
                                       "I31A.TMP","I31B.TMP","I31X.TMP","I31R1.TAG"};
 enum Bits:unsigned {A=1,B=2,X=4,Pending=8,TempA=16,TempB=32,TempX=64,Owner=128,Unknown=256};
 enum class Phase {Target,Source,Recover,Undo,Clean,Resources,Relation,Hash,Claim,Copy,Readback,
                   Open,Count,Index,Close,Confirm,Recheck,Publish,Finish};
 struct ReadPort final:hanime::StateFilePort {
  r2::FileOps& io;
  int fd[2]={-1,-1};
  explicit ReadPort(r2::FileOps& i):io(i){}
  ~ReadPort() override{for(unsigned n=0;n<2;++n)if(fd[n]>=0)close(n);}
  bool current()const override{return io.current();}
  FileResult open(unsigned n,bool create)override{
   if(create||n>1||fd[n]>=0)return FileResult::Error;
   fd[n]=io.stage(n,false);return fd[n]<0?FileResult::Error:FileResult::Ok;
  }
  bool size(unsigned n,uint64_t& length)override{
   struct stat st{};
   if(n>1||io.size(fd[n],&st)||!S_ISREG(st.st_mode)||st.st_size<0)return false;
   length=st.st_size;return true;
  }
  hanime::FileTransfer read(unsigned n,uint64_t off,void* p,size_t count)override{
   if(n>1||off>16*1024*1024)return {};
   auto got=io.read(fd[n],p,count,off_t(off));
   return {got==ssize_t(count),got>0?size_t(got):0};
  }
  hanime::FileTransfer write(unsigned,uint64_t,const void*,size_t)override{return {};}
  bool sync(unsigned)override{return false;}
  bool truncate(unsigned,uint64_t)override{return false;}
  bool close(unsigned n)override{if(n>1)return false;int f=fd[n];fd[n]=-1;return f<0||io.close(f)==0;}
 };
 Resources& resources;
 r2::FileOps io;
 ReadPort port{io};
 Phase phase=Phase::Target;
 Tag tag;
 DIR* directory=nullptr;
 unsigned seen=0,found=0,files=0,slot=0;
 bool degraded=false,cleanup=false;
 int src=-1,dst=-1;
 size_t offset=0,length=0;
 hanime::Sha256 hash;
 std::array<uint8_t,1024> buffer{};
 std::shared_ptr<TfReader> data,proof;
 std::unique_ptr<hanime::VerifiedResourceReader> auth;
 std::unique_ptr<hanime::StateV3> state;
 std::unique_ptr<hanime::BoundedUserState> counts;
 std::unique_ptr<r1::PersonalIndex> index;

 static void point(const char* event){
#if R2_HOST_TEST
  if(r2::transferTest.checkpoint)r2::transferTest.checkpoint(event);
#else
  (void)event;
#endif
 }
 static std::string path(unsigned n){return std::string(r2::StateRoot)+"/"+names[n];}
 static std::string pathLocal(){return std::string(r2::StateRoot)+"/LOCAL.J01";}
 static int inspect(const char* p,bool dir=false){
  struct stat s{};
#if R2_HOST_TEST
  if(::lstat(p,&s))return errno==ENOENT?0:-1;
  if(!dir&&s.st_nlink!=1)return -1;
#else
  if(::stat(p,&s))return errno==ENOENT?0:-1;
#endif
  return (dir?S_ISDIR(s.st_mode):S_ISREG(s.st_mode))?1:-1;
 }
 int exists(unsigned n)const{return io.current()?inspect(path(n).c_str()):-1;}
 // EOF is accepted only after a successful open, clean readdir and closedir.
 // One entry per turn; never follow a pathname supplied by a directory entry.
 int scan(bool old){
  if(!io.current())return -1;
  const char* root=old?r2::LegacyRoot:r2::StateRoot;
  if(!directory){
   seen=0;
#if R2_HOST_TEST
   if(old)++r2::transferTest.old_scans;
#endif
   int have=inspect(root,true);if(have<0)return -1;
   if(!have)return 1;
   directory=::opendir(root);if(!directory)return -1;
  }
  errno=0;
  auto entry=::readdir(directory);
  if(!entry){
   int err=errno;DIR* d=directory;directory=nullptr;
   return ::closedir(d)||err?-1:1;
  }
  const char* name=entry->d_name;
  if(!strcmp(name,".")||!strcmp(name,".."))return 0;
  for(const char* k:{".DS_Store","._.DS_Store","Thumbs.db","desktop.ini"})
   if(!strcasecmp(k,name))return inspect((std::string(root)+"/"+k).c_str())==1?0:-1;
  for(unsigned i=0;i<(old?4u:8u);++i)if(!strcasecmp(names[i],name)){
   if(seen&(1u<<i)||inspect((std::string(root)+"/"+names[i]).c_str())!=1)return -1;
   seen|=1u<<i;return 0;
  }
  seen|=Unknown;return 0;
 }
 bool makeRoot(){
  if(!io.current())return false;
  const int have=inspect(r2::StateRoot,true);
  return have==1||(!have&&!::mkdir(r2::StateRoot,0700)&&inspect(r2::StateRoot,true)==1);
 }
 bool renameNew(unsigned from,unsigned to){
  // Single loop owner, no concurrent card writer. FAT rename does not replace.
  return exists(from)==1&&exists(to)==0&&io.current()&&!::rename(path(from).c_str(),path(to).c_str())
   &&exists(from)==0&&exists(to)==1;
 }
 bool removeTemp(unsigned n){
  return n>=4&&n<=7&&exists(n)==1&&io.current()&&!::unlink(path(n).c_str());
 }
 static bool readTag(r2::FileOps& io,Tag& t){
  if(!io.current()||inspect(path(7).c_str())!=1)return false;
  int fd=io.stage(3,false);if(fd<0)return false;
  struct stat st{};
  bool ok=!io.size(fd,&st)&&st.st_size==sizeof t&&io.read(fd,&t,sizeof t,0)==ssize_t(sizeof t);
  return !io.close(fd)&&ok&&t.valid();
 }
 bool claim(){
  tag.seal=tag.checksum();
  int fd=io.stage(3,true);if(fd<0)return false;
  bool ok=io.write(fd,&tag,sizeof tag,0)==ssize_t(sizeof tag)&&!io.sync(fd);
  if(io.close(fd)||!ok){removeTemp(7);return false;} // Only our just-created file.
  Tag again;return readTag(io,again)&&again.seal==tag.seal;
 }
 void begin(Phase p){phase=p;slot=0;}
 bool closeFile(int& fd){int was=fd;fd=-1;return was<0||io.close(was)==0;}
 // Whole-source preflight identifies this attempt. Hash again during copy,
 // on the closed staging files, and against the source just before publication.
 int stream(){
  const bool undo=phase==Phase::Recover;
  const bool copy=phase==Phase::Copy;
  const unsigned limit=undo?(tag.bytes[2]==Digest{}?2:3):files;
  if(slot==limit)return 1;
  if(src<0){
   if(undo&&(found&(1u<<slot)))src=io.open(path(slot),O_RDONLY);
   else if(undo||phase==Phase::Readback)src=io.stage(slot,false);
   else src=io.legacy(slot);
   struct stat s{};
   if(src<0||io.size(src,&s)||!S_ISREG(s.st_mode)||s.st_size<0||
      uint64_t(s.st_size)>(slot==2?128+r1::BitmapBytes+r1::JournalLimit:16*1024*1024))return -1;
   length=size_t(s.st_size);offset=0;hash=hanime::Sha256();
   if(copy){dst=io.stage(slot,true);if(dst<0)return -1;}
   return 0;
  }
  if(offset<length){
   const size_t n=std::min(buffer.size(),length-offset);
   if(io.read(src,buffer.data(),n,offset)!=ssize_t(n))return -1;
#if R2_HOST_TEST
   if(!undo&&phase!=Phase::Readback)r2::transferTest.old_bytes+=n;
#endif
   if(copy){
    if(io.write(dst,buffer.data(),n,offset)!=ssize_t(n))return -1;
#if R2_HOST_TEST
    r2::transferTest.copy_bytes+=n;
#endif
    point("copy");
   }
   hash.update(buffer.data(),n);offset+=n;return 0;
  }
  struct stat end{};
  if(io.size(src,&end)||uint64_t(end.st_size)!=length||!closeFile(src))return -1;
  if(copy&&(io.sync(dst)||!closeFile(dst)))return -1;
  auto digest=hash.final();
  if(phase==Phase::Hash)tag.bytes[slot]=digest;
  else if(tag.bytes[slot]!=digest)return -1;
  ++slot;return 0;
 }
 // Pinned resource bootstrap only. Normal on-demand proof checks stay in force.
 int relation(){
  if(resources.shared.info().registry_namespace!=Resources::Namespace||
     resources.shared.info().shared_bundle_id!=r1::relation_pin.shared_bundle_id||
     !resources.shared.verified_release()||
     resources.shared.verified_release()->file_sha256!=r1::relation_pin.required_shared_sha256)return -1;
  if(!data){data=std::make_shared<TfReader>(resources.mount(),R2_RELATION_ROOT "/relations.bgr",0);return data->valid()?0:-1;}
  if(!proof){proof=std::make_shared<TfReader>(resources.mount(),R2_RELATION_ROOT "/relations.hnv",0);return proof->valid()?0:-1;}
  if(!auth){
   auth=std::make_unique<hanime::VerifiedResourceReader>(data,proof,r1::relation_pin,hanime::VerifiedResourceConfig{4,8,1024});
   return auth->prepare_bootstrap()?0:-1;
  }
  const auto s=auth->advance_bootstrap({1,1024,1024}).status;
  if(s==hanime::ResourceReadStatus::Pending)return 0;
  if(s!=hanime::ResourceReadStatus::Ready||!auth->read(0,buffer.data(),128)||memcmp(buffer.data(),"BGR301",6))return -1;
  auth.reset();data.reset();proof.reset();return 1;
 }
 static bool badPayload(const char* error){
  for(auto k:{"BITMAP_BODY_CHECKSUM","BITMAP_PADDING","BITMAP_DIMENSIONS","BITMAP_FILE_SIZE",
              "JOURNAL_INCOMPLETE","JOURNAL_HEADER_CHAIN","JOURNAL_BODY_CHECKSUM","JOURNAL_WORD","INDEX_STATE_GAP"})
   if(!strcmp(k,error))return true;
  return false;
 }
 public:
 bool needsCleanup()const{return cleanup;}
 // Only after the production reader has accepted the destination pair.
 // Cleanup is optional. An error or a residual file must never demote that pair.
 static void finish(Resources& resources){
  r2::FileOps io(resources.mount());
  Tag t;
  if(!readTag(io,t))return;
  for(unsigned i=4;i<7;++i)if(!io.current()||inspect(path(i).c_str())!=0)return;
  if(io.current())::unlink(path(7).c_str());
 }
 explicit LearningInheritance(Resources& r):resources(r),io(r.mount()){}
 ~LearningInheritance(){
  if(directory&&io.current())::closedir(directory);
  closeFile(src);closeFile(dst);
 }
 Result step(){
  constexpr Result wait=Result::Pending,fail=Result::Blocked;
#if R2_HOST_TEST
  ++r2::transferTest.steps;
#endif
  if(!io.current())return fail;
  switch(phase){
   case Phase::Target:{
    if(!directory){
     const int dir=inspect(r2::StateRoot,true);if(dir<0)return fail;
     if(dir){
      const int a=exists(0),b=exists(1);if(a<0||b<0)return fail;
      if(a&&b){
       // An active or damaged pair always goes to StateV3, never to the old card.
       // A stale tag alone is not authority to replay or erase anything.
       cleanup=exists(7)==1;
       return Result::Existing;
      }
     }
    }
    const int r=scan(false);if(r<=0)return r?fail:wait;
    found=seen;
    if(found){
     if((found&(Unknown|A|Pending))||!(found&Owner)||!readTag(io,tag))return fail;
     if(found&(B|X)){
      // Before A is published B and the index may already have moved. Require
      // the exact contents of every member and a unique location for each.
      if(!(found&TempA)||bool(found&B)==bool(found&TempB)||
         ((found&X)&&(found&TempX))||bool(found&(X|TempX))!=(tag.bytes[2]!=Digest{}))return fail;
      begin(Phase::Recover);return wait;
     }
     if((found&TempX)&&tag.bytes[2]==Digest{})return fail;
    }
    phase=Phase::Source;return wait;
   }
   case Phase::Recover:{
    int s=stream();if(s<0)return fail;
    if(s)phase=Phase::Undo;
    return wait;
   }
   case Phase::Undo:{
    if(exists(0)!=0)return fail;
    for(unsigned i:{1u,2u})if(found&(1u<<i)){
     if(!renameNew(i,i+4))return fail;
     found=(found&~(1u<<i))|(TempA<<i);return wait;
    }
    phase=Phase::Source;return wait;
   }
   case Phase::Source:{
    int r=scan(true);if(r<=0)return r?fail:wait;
    if(!seen&&!found){
     files=0;phase=Phase::Claim;return wait;
    }
    if((seen&(A|B))!=(A|B))return fail;
    files=(seen&X)?3:2;degraded=files==2;
    // A .pending is never opened, even if it is the only index on the card.
    phase=found?Phase::Clean:Phase::Resources;return wait;
   }
   case Phase::Clean:{
    if(exists(0)!=0||exists(1)!=0||exists(2)!=0)return fail;
    for(unsigned i=4;i<8;++i)if(found&(1u<<i)){
     if(!removeTemp(i))return fail;
     found&=~(1u<<i);return wait;
    }
    tag=Tag{};phase=Phase::Resources;return wait;
   }
   case Phase::Resources:{
    if(resources.state()==ResourceState::Error)return fail;
    if(resources.state()==ResourceState::Dormant)resources.start(resources.rules());
    if(!resources.ready()){resources.service();return wait;}
    phase=Phase::Relation;return wait;
   }
   case Phase::Relation:{
    if(resources.state()==ResourceState::Error)return fail;
    if(!resources.ready()){resources.service();return wait;}
    int s=relation();if(s<0)return fail;
    if(s)begin(Phase::Hash);
    return wait;
   }
   case Phase::Hash:case Phase::Copy:case Phase::Readback:case Phase::Confirm:{
    int s=stream();if(s<=0)return s?fail:wait;
    if(phase==Phase::Hash)begin(Phase::Claim);
    else if(phase==Phase::Copy){point("synced");begin(Phase::Readback);}
    else if(phase==Phase::Readback)begin(Phase::Open);
    else begin(Phase::Recheck);
    return wait;
   }
   case Phase::Claim:{
    if(!directory&&!makeRoot())return fail;
    int s=scan(false);if(s<=0)return s?fail:wait;
    if(seen)return fail;
    if(!files)return Result::Fresh;
    if(!claim())return fail;
    point("claimed");begin(Phase::Copy);return wait;
   }
   case Phase::Open:{
    state=std::make_unique<hanime::StateV3>(port,LearningTrial::stateConfig());
    if(state->begin_open(false)!=Status::Pending)return fail;
    phase=Phase::Count;return wait;
   }
   case Phase::Count:{
    const auto s=state->advance_open(LearningTrial::Budget).status;
    if(s==Status::Pending)return wait;
    if(s!=Status::Ready||!state->ready())return fail;
    if(files==2){phase=Phase::Close;return wait;}
    counts=std::make_unique<hanime::BoundedUserState>(*state,Resources::Namespace,
       hanime::UserStateConfig{LearningTrial::H,64,8,LearningTrial::B,LearningTrial::M,true});
    if(!counts->valid())return fail;
    index=std::make_unique<r1::PersonalIndex>(*counts,resources,path(6));
    phase=Phase::Index;return wait;
   }
   case Phase::Index:{
    const bool ok=index->verifyLoad();
#if R2_HOST_TEST
    r2::transferTest.peak=std::max<uint64_t>(r2::transferTest.peak,index->cost().memory);
#endif
    if(!ok){
     // Only deterministic payload defects permit the pre-existing accurate E
     // fallback. A binding, allocation or I/O failure blocks the whole attempt.
     if(!badPayload(index->error()))return fail;
     degraded=true;
    }else if(!index->persistence().loaded)return wait;
    index.reset();counts.reset();phase=Phase::Close;return wait;
   }
   case Phase::Close:{
    const auto result=state->advance_close(LearningTrial::Budget).status;
    if(result==Status::Pending)return wait;
    if(result!=Status::ClosedSaved)return fail;
    state.reset();point("verified");begin(Phase::Confirm);return wait;
   }
   case Phase::Recheck:{
    int s=scan(false);if(s<=0)return s?fail:wait;
    Tag again;
    if(seen!=(Owner|TempA|TempB|(files==3?TempX:0u))||!readTag(io,again)||again.seal!=tag.seal)return fail;
    point("publish");phase=Phase::Publish;return wait;
   }
   case Phase::Publish:{
    // A is the final gate. Never replace an existing final name. Any interrupted
    // prefix can be recognized from the sealed set, not by its age or filenames.
    if(resources.state()==ResourceState::Error)return fail;
    if(!resources.ready()){resources.service();return wait;}
    if(exists(0)!=0||exists(3)!=0||
       inspect(pathLocal().c_str())!=0)return fail;
    if(slot==0){
     if(exists(1)!=0||exists(2)!=0)return fail;
     if(!degraded&&!renameNew(6,2))return fail;
     ++slot;point("index");return wait;
    }
    if(slot==1){if(!renameNew(5,1))return fail;++slot;point("second");return wait;}
    if(exists(1)!=1||exists(2)!=(degraded?0:1)||!renameNew(4,0))return fail;
    phase=Phase::Finish;point("active");return wait;
   }
   case Phase::Finish:
    if(degraded&&files==3&&!removeTemp(6))return Result::CountsOnly;
    cleanup=true;return degraded?Result::CountsOnly:Result::Imported;
  }
  return fail;
 }
};
}
