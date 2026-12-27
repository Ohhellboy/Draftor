// SPDX-License-Identifier: Apache-2.0
// Included only by device_ime.cpp. All interactions run on the ordinary HID path.
namespace ime_device {
using Page=ManualPage;
using Str=std::string_view;
static unsigned han(Str w,size_t i){
 if(i+3>w.size())return 0;
 auto b=reinterpret_cast<const unsigned char*>(w.data()+i);
 if(b[0]<0xe4||b[0]>0xe9||(b[1]&192)!=128||(b[2]&192)!=128)return 0;
 auto c=((b[0]&15u)<<12)|((b[1]&63u)<<6)|(b[2]&63u);
 return c>=0x4e00&&c<=0x9fff?c:0;
}
void ManualPage::flash(const char* text,bool error){
 hint=text;blink=error?6:0;tick=uint32_t(clockUs()/1000);
}
void ManualPage::advance(uint32_t now,bool& dirty){
 if(!*hint)return;
 if(blink&&int32_t(now-tick)>=135){--blink;tick=now;dirty=true;}
 if(!blink&&int32_t(now-tick)>=2600){hint="";dirty=true;}
}
void ManualPage::split(Str s){
 n=strlen(item.word)/3;at=0;replace=true;
 memset(py,0,sizeof py);bool gap=false;
 for(unsigned i=0;i<n;++i){
  if(!s.empty()){
   auto end=s.find(' ');auto part=s.substr(0,end);
   if(part.size()<=6)memcpy(py[i],part.data(),part.size());
   s=end==Str::npos?Str{}:s.substr(end+1);
  }else strcpy(py[i],ColdWords::prefill(han(item.word,3*i)));
  if(!gap&&!py[i][0]){gap=true;at=i;}
 }
}
bool ManualPage::join(char* dest){
 size_t len=0;
 for(unsigned i=0;i<n;++i){
  if(!ColdWords::spell(py[i])){at=i;replace=true;flash("请补全或修正读音");return false;}
  if(i)dest[len++]=' ';
  auto bytes=strlen(py[i]);memcpy(dest+len,py[i],bytes);len+=bytes;
 }
 dest[len]=0;return true;
}
void ManualPage::load(const ColdWords& words){
 total=words.registrations();
 if(index>=total)index=total?total-1:0;
 shown=0;
 auto begin=index-index%Rows;
 for(;shown<Rows&&begin+shown<total;++shown){
  if(!words.get(begin+shown,rows[shown])){flash("读取失败，请重开");break;}
 }
 item=index%Rows<shown?rows[index%Rows]:Registration{};
}
void ManualPage::next(const ColdWords& words){
 remaining=search.input.view().query.empty()?0:total;
 scan=index+(found?1:0);
 if(remaining)step(words);
}
void ManualPage::step(const ColdWords& words){
 auto q=search.input.view().query;
 for(unsigned j=0;j<6&&remaining;++j){
  size_t i=scan++%total;--remaining;
  Registration row;char full[49],xh[17];
  if(!words.get(i,row)){remaining=0;flash("读取失败，请重开");return;}
  if(!ColdWords::projectCode(row.reading,strlen(row.word)/3,full,xh))continue;
  bool hit=false;
  for(Str text:{Str(row.word),Str(row.reading),Str(full),Str(xh)})if(text.find(q)!=Str::npos)hit=true;
  if(hit){remaining=0;index=i;found=true;load(words);flash("");return;}
 }
 if(!remaining)flash("没有找到");
}
bool DeviceIme::recentCurrent()const{
 auto stamp=app_.editStamp();
 return fresh_span_&&fresh_end_==app_.document.cursorByte()&&fresh_session_==app_.session.sessionSerial()&&
        stamp.focus==fresh_stamp_.focus&&stamp.revision==fresh_stamp_.revision&&stamp.selection==fresh_stamp_.selection;
}
void DeviceIme::rememberInsertion(){
 auto& t=sink_.target();
 if(t.kind!=TextTarget::Body){fresh_span_=0;return;}
 const auto end=app_.document.cursorByte(),start=t.selected?t.begin:t.cursor;
 auto body=app_.document.text();
 bool chain=!t.selected&&start==fresh_end_&&t.session==fresh_session_&&fresh_stamp_.focus==t.stamp.focus&&
      fresh_stamp_.revision==t.stamp.revision&&fresh_stamp_.selection==t.stamp.selection;
 size_t i=end;
 while(i>=start+3&&end-i<24&&han(body,i-3))i-=3;
 fresh_span_=std::min<size_t>(24,end-i+(chain&&i==start?fresh_span_:0));
 fresh_end_=end;fresh_stamp_=app_.editStamp();fresh_session_=t.session;
}
bool DeviceIme::openEntry(){
 auto& p=page_;const auto body=app_.document.text();auto s=app_.editor.selection();
 size_t a=s.begin,b=s.end;p.explicitRange=s.has_selection;
 if(!s.has_selection){
  if(!recentCurrent()||fresh_span_<6){p.flash("请先选择二至八个汉字",true);return false;}
  b=fresh_end_;a=b-fresh_span_;
 }
 if(b<a||b>body.size()||b-a<6||b-a>24||(b-a)%3){
  p.flash(b>a+24?"选区过长，最多八字":"请选择二至八个连续汉字",true);return false;
 }
 for(size_t i=a;i<b;i+=3)if(!han(body,i)){p.flash("选区只能包含汉字",true);return false;}
 p.available=(b-a)/3;memcpy(p.range,body.data()+a,b-a);p.range[b-a]=0;
 p.item={};strcpy(p.item.word,p.range+(s.has_selection?0:b-a-6));
 Registration old;
 if(words_.find(p.item.word,old))p.item=old;
 p.split(p.item.reading);p.mode=Page::Preview;return true;
}
void DeviceIme::removePrompt(const VisibleItem& item){
 auto& p=page_;
 if(wubi()||item.bytes<6||item.bytes>24||item.bytes%3){p.flash("仅支持拼音词语");return;}
 Str name(item.text.data(),item.bytes);
 for(size_t i=0;i<name.size();i+=3)if(!han(name,i)){p.flash("只支持连续汉字");return;}
 auto code=raw().substr(item.begin,item.end-item.begin);
 if(ColdWords::keyFor(name)!=item.key||!words_.describe(name,code,resources_.rules()==hanime_extension::SchemeRules::R1Xiaohe,p.item)){
  p.flash("无法核对当前候选");return;
 }
 p.target=sink_.target();p.key=item.key;p.frame=window_->view().generation;p.mode=Page::AltDelete;
 p.flash("");app_.dirtyDisplay=true;
}
uint64_t DeviceIme::manualPaintTicket()const{
 const auto& p=page_;
 if(!p.confirming()||p.revision==UINT64_MAX||!p.edition||p.edition!=words_.edition()||
    !sink_.matches(p.target)||targetScope()!=0||words_.uncertain())return 0;
 return p.revision;
}
void DeviceIme::manualPresented(uint64_t ticket,uint64_t completed){
 auto& p=page_;
 if(!ticket||!completed||ticket!=manualPaintTicket()){p.shownUs=0;return;}
 const bool horizontal=app_.horizontalImeSurface();
 if(!p.shownUs||p.horizontal!=horizontal){p.shownUs=completed;p.horizontal=horizontal;}
}
bool DeviceIme::continueRemoval(const s3hid::Event& e){
 const auto& x=removal_;
 if(!x.current||x.current!=resource_owner_||e.epoch!=x.epoch||e.route_epoch!=x.route||
    !e.received_us||e.received_us<x.since||int32_t(e.ms-x.ms)<0||
    (e.received_us==x.since&&e.ms==x.ms)||e.mods||!chinese_||quarantined_||
    page_.open()||targetScope()!=0||!app_.imeTextTargetAvailable()||
    !sink_.matches(page_.target)||!resources_.ready()||!resources_.mount()->available)return false;
 if(e.usage!=41&&e.usage!=42&&(e.usage<4||e.usage>29))return false;
 current_event_ms_=e.ms;
 if(e.usage==41){discard();noteIntent(CancelledByUser,e,current_action_);return true;}
 if(e.usage==42){
  auto n=raw().size();
  noteIntent(n?edit(n-1,n,{},0):uint8_t(EditNoChange),e,current_action_);return true;
 }
 auto result=append(char('a'+e.usage-4),0);
 if(result==RawEdited&&letters_since_choice_<UINT16_MAX)++letters_since_choice_;
 if(result==CapacityRejected){page_.flash("拼音长度已满");app_.dirtyDisplay=true;}
 noteIntent(result,e,current_action_);return true;
}
void DeviceIme::finishEntry(bool remove,const s3hid::Event& e){
 auto& p=page_;bool alt=p.mode==Page::AltDelete;
 if(!manualPaintTicket()||!p.shownUs||e.received_us<=p.shownUs||p.horizontal!=app_.horizontalImeSurface()||
    e.epoch!=p.keyboard||e.route_epoch!=p.route){
  p.flash("请看清后松开再按确认");return;
 }
 p.invalidate();
 if(!sink_.matches(p.target)||(alt&&(!window_||!composition_||!sink_.current()||
     !composition_->ranking_is_current()||p.frame!=window_->view().generation||
     p.frame!=window_->onScreenGeneration()))){
  p.mode=Page::Closed;p.flash("页面已变化，请重试");return;
 }
 char py[56]{};
 if(!remove&&!p.join(py))return;
 std::array<char,DeviceCompositionConfig.raw_bytes+1> rawCopy{};size_t used=0;
 if(alt){used=raw().size();memcpy(rawCopy.data(),raw().data(),used);}
 retireLearningConsumers();reset_refresh_=false;
 const auto previous=resource_owner_;
 resource_owner_=resource_owner_==UINT32_MAX?1:resource_owner_+1;
 removal_={};
 bool ok=remove?words_.erase(resources_,font_,learning_,p.item.word,p.key):
                words_.collect(resources_,font_,learning_,p.item.word,py);
 if(used){
  auto result=edit(0,0,{rawCopy.data(),used},0);
  if(ok&&alt&&result==RawEdited)
   removal_={previous,resource_owner_,e.epoch,e.route_epoch,e.ms,e.received_us};
 }
 p.edition=words_.edition();
 p.flash(words_.message());
 if(alt||p.mode==Page::Preview||(words_.uncertain()&&!words_.recovering()))p.mode=Page::Closed;
 else{
  if(ok&&p.mode==Page::Modify)p.index=0;
  p.mode=Page::Library;p.load(words_);
 }
}
void DeviceIme::libraryKey(const s3hid::Event& e){
 auto& p=page_;auto u=e.usage;
 if(p.mode==Page::Search){
  auto& input=p.search.input;
  if(u==41){p.remaining=0;input.close(p.search,false);p.mode=Page::Library;return;}
  if(u==40){p.next(words_);return;}
  if(u==80)input.moveQueryCursorLeft();
  else if(u==79)input.moveQueryCursorRight();
  else if(u==42)input.eraseQueryBackward();
  else if(u==76)input.eraseQueryForward();
  else if(u==4&&(e.mods&0x11))input.selectQuery();
  else if(u>=4&&u<=29&&!e.mods){char c='a'+u-4;input.insertQueryUtf8({&c,1});}
  p.found=false;p.next(words_);return;
 }
 if(u==41){p.mode=p.mode==Page::Detail?Page::Library:Page::Closed;return;}
 if(u==9&&(e.mods&0x11)){
  p.mode=Page::Search;p.search.input.open(p.search,false);p.search.input.setQuery({});p.found=false;return;
 }
 if(!p.total||!*p.item.word)return;
 if(u==21&&!e.mods){
  if(!p.item.local){p.flash("电脑登记请在电脑修改");return;}
  p.back=p.mode;p.mode=Page::Modify;p.split(p.item.reading);return;
 }
 if(u==7&&!e.mods){
  if(p.item.removed){p.flash("本词已移出");return;}
  p.key=ColdWords::keyFor(p.item.word);p.back=p.mode;p.mode=Page::Delete;return;
 }
 if(p.mode==Page::Detail)return;
 if(u==40){p.mode=Page::Detail;return;}
 if(u==81&&p.index+1<p.total)++p.index;
 if(u==82&&p.index)--p.index;
 if(u==79)p.index=std::min<size_t>(p.index+Page::Rows,p.total-1);
 if(u==80)p.index=p.index>=Page::Rows?p.index-Page::Rows:0;
 p.load(words_);
}
bool DeviceIme::manualKey(const s3hid::Event& e){
 auto& p=page_;const auto u=e.usage;
 const bool chord=(e.mods&0x11)&&!(e.mods&0xcc)&&u==13;
 bool alt=(e.mods&0x44)&&!(e.mods&0xbb)&&u>=30&&u<=36;
 if(!p.open()&&!chord&&!alt)return false;
 if(p.open()&&u==41)p.cancelledUs=e.received_us;
 if(!app_.imeTextTargetAvailable()||targetScope()!=0){if(!p.open())return false;p.invalidate();p.mode=Page::Closed;return true;}
 if(!p.open()&&wubi())return false;
 app_.dirtyDisplay=true;p.flash("");
 if(p.open()&&(!sink_.matches(p.target)||p.edition!=words_.edition()||!p.edition||
    p.keyboard!=e.epoch||p.route!=e.route_epoch)){
  p.invalidate();p.mode=Page::Closed;p.flash("页面已变化，请重试");return true;
 }
 // Enter never acknowledges a revision which it has not seen. Navigation
 // and spelling remain asynchronous and can change the revision in bursts.
 if(!(p.confirming()&&u==40&&!e.mods))p.invalidate();
 if(!p.open()){
  if(reset_active_||words_.pending()||!resources_.ready()||words_.uncertain()){p.flash("请等待词库就绪");return true;}
  p.edition=words_.edition();p.keyboard=e.epoch;p.route=e.route_epoch;
  if(!p.edition){p.flash("词库未就绪");return true;}
  if(alt)return resetIntent(e);
  if(active()||quarantined_){p.flash("请先完成输入");return true;}
  EditorSink guard(app_);if(!guard.bind(0,0))return true;p.target=guard.target();
  if(e.mods&0x22){p.mode=Page::Library;p.index=0;p.load(words_);}
  else openEntry();
  return true;
 }
 if(p.mode==Page::Library||p.mode==Page::Detail||p.mode==Page::Search){libraryKey(e);return true;}
 if(u==41){p.mode=(p.mode==Page::Modify||p.mode==Page::Delete)?p.back:Page::Closed;return true;}
 bool remove=p.mode==Page::Delete||p.mode==Page::AltDelete;
 if(u==40&&!e.mods){finishEntry(remove,e);return true;}
 if(remove)return true;
 if(u>=31&&u<=37&&p.mode==Page::Preview&&!p.explicitRange){
  auto n=unsigned(u-29);if(n>p.available){p.flash("连续输入不足");return true;}
  p.item={};strcpy(p.item.word,p.range+3*(p.available-n));Registration old;
  if(words_.find(p.item.word,old))p.item=old;
  p.split(p.item.reading);return true;
 }
 if(u==80||u==82){if(p.at)--p.at;p.replace=true;return true;}
 if(u==79||u==81||u==44||u==43){
  if(p.at+1<p.n)++p.at;p.replace=true;return true;
 }
 auto dest=p.py[p.at];size_t len=strlen(dest);
 if(u==42){if(len)dest[len-1]=0;p.replace=false;}
 else if(u>=4&&u<=29&&!e.mods){
  if(p.replace)len=0;
  if(len<6){dest[len]='a'+u-4;dest[len+1]=0;p.replace=false;}
  else p.flash("音节最多六个字母");
 }
 return true;
}
} // namespace
