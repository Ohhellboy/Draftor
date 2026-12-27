#pragma once
#include "power_l1.hpp"
namespace draftor::power {
inline constexpr int IconX=272,IconY=6,TitleRight=IconX-4;
template<class Pixel>
void icon(Level level,Pixel pixel){
 auto dot=[&](int x,int y){pixel(IconX+x,IconY+y);};
 for(int x=0;x<19;++x){dot(x,0);dot(x,10);}
 for(int y=1;y<10;++y){dot(0,y);dot(18,y);}
 for(int y=3;y<8;++y){dot(19,y);dot(20,y);}
 if(level==Level::Unknown){
  // A hand-drawn question mark, independent of font availability.
  for(int x=8;x<=10;++x)dot(x,2);
  dot(7,3);dot(11,3);dot(11,4);dot(10,5);dot(9,5);dot(9,6);dot(9,8);
  return;
 }
 for(int i=0;i<int(level);++i)
  for(int x=2+i*4;x<5+i*4;++x)
   for(int y=2;y<9;++y)dot(x,y);
}
}
