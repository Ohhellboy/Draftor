#pragma once
// SPDX-License-Identifier: Apache-2.0
#if BGIME_L2_R1_TEST_ONLY
#include "editor_hud.hpp"
namespace s3app {
// Identical monochrome renderer for Host and ROT180. Uses the already staged
// four rows, not the lexicon or its I/O port. The active field is inverted.
struct WordPaint {
 const s3host::FontPort& font;
 MetadataFont small;
 void (*fill)(int,int,int,int,bool);
 void (*ink)(int,int,bool);
 WordPaint(const s3host::FontPort& f,void(*rect)(int,int,int,int,bool),void(*pixel)(int,int,bool)):
   font(f),small(f),fill(rect),ink(pixel){}
 void text(std::string_view t,int x,int y,bool black=true,bool big=false,int limit=294)const{
  for(size_t i=0;i<t.size();i=editor::nextUtf8Boundary(t,i)){
   auto cp=display::scalar(t,i);auto g=big?font.glyph(cp):small.glyph(cp);
   int scale=1;
   if(!big&&g.missing&&cp>127){g=font.glyph(cp);scale=2;}
   if(x+g.advance/scale>limit)break;
   for(int b=0;b<g.height;++b)for(int a=0;a<g.width;++a)
    if(g.bits[b*g.stride+a/8]&(0x80>>(a&7)))ink(x+(a+g.bearing)/scale,y+b/scale,black);
   x+=g.advance/scale;
  }
 }
 using Page=ime_device::ManualPage;
 const char* source(const ime_device::Registration& r)const{
  if(r.removed)return "电脑登记  已移出";
  if(r.local)return r.alsoPc?(r.divergent?"本机登记，电脑另有读音":"本机优先，电脑也有"):r.formal?"本机  系统也有":"本机";
  if(!r.package){
   if(r.alsoLocal&&r.alsoPc)return "系统、本机和电脑";
   if(r.alsoLocal)return "系统和本机";
   return r.alsoPc?"系统和电脑":"系统词库";
  }
  if(r.alsoLocal)return r.divergent?"电脑登记，本机另有读音":"电脑登记，本机优先";
  return r.formal?"电脑  系统也有":"电脑";
 }
 void pronunciation(std::string_view py,int x,int y,bool black)const{
  // A legal reading is at most eight syllables, six letters each.
  // Four plus four fit even on the narrow row. Wrap at a word boundary.
  if(editor_hud::width(py)<=272){text(py,x,y,black);return;}
  size_t split=0;unsigned spaces=0;
  for(size_t j=0;j<py.size();++j)if(py[j]==' '&&++spaces==4){split=j;break;}
  if(!split){while(split<py.size()&&editor_hud::width(py.substr(0,split+1))<=272)++split;}
  text(py.substr(0,split),x,y,black);
  if(split<py.size())text(py.substr(split+(py[split]==' ')),x,y+20,black);
 }
 [[gnu::noinline]] void draw(const Page& p,bool vertical) const{
  char buf[96];
  if(p.open()){
   if(vertical&&p.mode==Page::Preview){
    fill(0,0,202,400,false);fill(201,0,1,400,true);
    text("收入本机",12,12);text("竖排",158,12);fill(9,40,183,1,true);
    for(unsigned i=0;i<p.n;++i){
     int x=i<4?114:20,y=56+66*(i%4);bool focus=i==p.at;
     if(focus)fill(x-3,y-4,74,60,true);
     text(std::string_view(p.item.word+3*i,3),x+20,y,!focus,true);
     std::string_view syllable=p.py[i][0]?p.py[i]:"_";
     text(syllable,x+34-int(editor_hud::width(syllable))/2,y+34,!focus);
    }
    fill(9,322,183,1,true);
    text(p.explicitRange?"输入全拼替换":"2-8 选字数",11,331);
    text("方向键移动    空格下一字",11,355);
    text(*p.hint?p.hint:"Enter 保存    Esc 取消",11,379,true,false,198);
    return;
   }
   bool list=p.mode==Page::Library||p.mode==Page::Search;
   bool split=p.mode==Page::Preview||p.mode==Page::Modify;
   bool detail=p.mode==Page::Detail;
   int top=p.mode==Page::Preview?153:0;
   fill(0,top,300,400-top,false);fill(0,top,300,2,true);
   auto title=list?"我的词库":detail?"词条详情":p.mode==Page::Modify?"修改读音":split?"收入本机":"移出整个词";
   text(title,10,top+13);
   if(list||detail)snprintf(buf,sizeof buf,"%u / %u",unsigned(p.total?p.index+1:0),unsigned(p.total));
   else snprintf(buf,sizeof buf,"%s",vertical?"竖排":"横排");
   text(buf,290-editor_hud::width(buf),top+13);
   fill(8,top+40,284,1,true);
   if(list){
    if(p.mode==Page::Search){
     auto q=p.search.input.view();text("查找",10,53);text(q.query,50,53);
     fill(50+editor_hud::width(q.query.substr(0,q.query_cursor)),51,1,18,true);
    }else text("上下选择    左右翻页    Ctrl+F 查找",10,53);
    for(unsigned i=0;i<p.shown;i++){
     const auto& row=p.rows[i];bool selected=i==p.index%Page::Rows;int y=81+65*i;
     if(selected)fill(6,y-3,288,62,true);
     if(row.divergent){
      text(row.word,12,y,!selected,false,145);
      text(row.local?"本机 · 电脑异读":"电脑 · 本机异读",150,y,!selected);
      pronunciation(row.reading,12,y+19,!selected);
      continue;
     }
     text(row.word,14,y+1,!selected,true);
     text(source(row),15,y+36,!selected);
     snprintf(buf,sizeof buf,"%s%u",row.local?"L":"P",unsigned(row.id));text(buf,223,y+36,!selected);
    }
    if(!p.total)text("还没有收录词语",92,180);
    text(p.mode==Page::Search?"Enter 下一处     Esc 结束查找":"Enter 详情    R 改音    D 移出",10,350);
   }else if(split){
    for(unsigned i=0;i<p.n;++i){
     int x=11+71*(i%4),y=top+51+65*(i/4);bool focus=i==p.at;
     if(focus)fill(x-2,y-3,65,59,true);
     text(std::string_view(p.item.word+3*i,3),x+16,y,!focus,true);
     std::string_view syllable=p.py[i][0]?p.py[i]:"_";
     text(syllable,x+30-int(editor_hud::width(syllable))/2,y+34,!focus);
    }
    text(!p.explicitRange&&p.mode==Page::Preview?"2-8 选字数   空格下一字   方向键移动":"输入全拼替换    空格下一字",10,top+188);
    if(!top)text("仅改本机读音，保留其他来源",10,237);
   }else{
    text(p.item.word,11,top+56,true,true);
    text(source(p.item),10,top+96);
    pronunciation(p.item.reading,10,top+124,true);
    if(detail){
     snprintf(buf,sizeof buf,"%s%u  %s",p.item.local?"L":"P",unsigned(p.item.id),p.item.source);
     text(buf,10,187);
     if(!p.item.local){snprintf(buf,sizeof buf,"BGU1  %llu",(unsigned long long)p.item.package);text(buf,10,216);}
     text("R 修改本机读音    D 移出整个词",10,347);
    }else{
     if(p.item.formal&&(p.item.local||p.item.package)&&(p.item.alsoLocal||p.item.alsoPc))text("系统词库也有此词",10,169);
     fill(8,197,284,1,true);
     text("仅在正文拼音候选中隐藏",10,209);
     text("同词各读音一起移出",10,237);
     text("共享旧票清零，正文保留",10,265);
     text("重新收录从零票开始",10,293);
     text("系统词库和电脑原包保留",10,321);
    }
   }
   fill(8,372,284,1,true);
   text(list||detail?"Esc 返回":split?"Enter 确认保存    Esc 取消":"Enter 确认移出    Esc 取消",10,380);
  }
  if(*p.hint){
   fill(0,378,300,22,false);
   if(!(p.blink&1))text(p.hint,10,380);
  }
 }
};
}
#endif
