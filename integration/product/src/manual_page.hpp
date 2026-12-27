#pragma once
#define BGIME_MANUAL_R11 1
// SPDX-License-Identifier: Apache-2.0
#include "editor_sink.hpp"
#include "l2_words.hpp"
namespace ime_device {
// A private query editor: the body's cursor, session, match and query are never borrowed.
struct WordSearch final:hanime::find::DocumentPort {
 hanime::find::FindSession input{hanime::find::FindConfig{24}};
 hanime::find::SourceStamp sourceStamp()const noexcept override{return {};}
 std::string_view text()const noexcept override{return {};}
 size_t cursorByte()const noexcept override{return 0;}
 bool beginFindSession()noexcept override{return true;}
 bool revealMatch(size_t,size_t)noexcept override{return false;}
 bool placeCaretAtByte(size_t)noexcept override{return false;}
 void clearMatchHighlight()noexcept override{}
};
struct ManualPage {
 enum Mode {Closed,Preview,Library,Search,Detail,Modify,Delete,AltDelete} mode=Closed,back=Closed;
 static constexpr unsigned Rows=4;
 Registration rows[Rows],item;
 WordSearch search;
 size_t scan=0,remaining=0;
 size_t total=0,index=0,shown=0;
 char py[8][7]{},range[25]{};
 unsigned at=0,n=0,available=0;
 bool replace=true,explicitRange=false,found=false;
 const char* hint="";
 uint32_t tick=0;unsigned blink=0;
 hanime::StableLexemeKey key{};
 Target target;
 uint32_t frame=0;
 // The receipt covers the current, immutable revision of this modal page.
 // Every action or field mutation invalidates it before changing any value.
 std::shared_ptr<const void> edition;
 uint64_t revision=1,shownUs=0,cancelledUs=0;
 uint32_t keyboard=0,route=0;
 bool horizontal=false;
 bool confirming()const{return mode==Preview||mode==Modify||mode==Delete||mode==AltDelete;}
 void invalidate(){
  shownUs=0;
  if(revision!=UINT64_MAX)++revision;
 }
 bool open()const{return mode!=Closed;}
 void split(std::string_view);
 bool join(char* result);
 void load(const ColdWords&);
 void next(const ColdWords&);
 void step(const ColdWords&);
 void flash(const char*,bool error=false);
 void advance(uint32_t now,bool& dirty);
};
} // namespace
