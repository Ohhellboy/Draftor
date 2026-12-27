#pragma once
#include <cstdint>

// Editor indication only. A cached level is never evidence of a live cell.
namespace draftor::power {
enum class Level : std::uint8_t { Unknown, One, Two, Three, Four };
inline constexpr int ThresholdMv[]{3600,3800,3950}; // provisional 1S Li-ion, battery side
inline constexpr int HysteresisMv=30;               // per side
inline constexpr std::uint32_t IntervalMs=300000;

constexpr Level classify(int mv,Level prior) noexcept {
 unsigned bars=1;
 for(unsigned i=0;i<3;++i){
  const int offset=prior==Level::Unknown?0:(unsigned(prior)>i+1?-HysteresisMv:HysteresisMv);
  if(mv>=ThresholdMv[i]+offset)++bars;
 }
 return Level(bars);
}

enum class Result : std::uint8_t { Valid, RetryLater, Unavailable };
struct Reading {
 Result result;
 int raw=0;
 int mv=0;
 int error=0;
};

// No ADC ownership, clocks or display APIs here. The caller records a start
// only for an actual group. Deferred work cannot renew either timestamp.
struct State {
 std::uint32_t lastAttemptMs=0,lastSuccessMs=0;
 Level level=Level::Unknown;
 bool attempted=false,everSucceeded=false,unavailable=false;

 bool due(std::uint32_t now) const noexcept {
  return !unavailable&&(!attempted||std::uint32_t(now-lastAttemptMs)>=IntervalMs);
 }
 bool finish(std::uint32_t start,std::uint32_t end,Reading r) noexcept {
  attempted=true;
  lastAttemptMs=start;
  const Level before=level;
  if(r.result==Result::Valid){
   level=classify(r.mv,level);
   everSucceeded=true;
   lastSuccessMs=end;
  }else if(r.result==Result::Unavailable){
   level=Level::Unknown;
   unavailable=true;
  }
  return level!=before;
 }
};
}
