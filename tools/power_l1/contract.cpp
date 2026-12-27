#include "power_l1.hpp"
#include "display_schedule.hpp"
#include "stability_diagnostics.hpp"
#include <cassert>
#include <cstdio>

// Test doubles are intentionally confined to this translation unit.
using esp_err_t=int;
enum { ESP_OK, ESP_ERR_TIMEOUT, ESP_ERR_INVALID_ARG, ESP_ERR_NOT_SUPPORTED,
       ESP_ERR_INVALID_STATE, ESP_ERR_INVALID_RESPONSE, ESP_ERR_NOT_FOUND };
enum { ADC_UNIT_1=1, ADC_CHANNEL_3=3, ADC1_CHANNEL_3_GPIO_NUM=4, ADC_ULP_MODE_DISABLE=0,
       ADC_ATTEN_DB_12=12, ADC_BITWIDTH_12=12 };
using adc_oneshot_unit_handle_t=int*;
using adc_cali_handle_t=int*;
struct adc_oneshot_unit_init_cfg_t {int unit_id,ulp_mode;};
struct adc_oneshot_chan_cfg_t {int atten,bitwidth;};
struct adc_cali_curve_fitting_config_t {int unit_id,chan,atten,bitwidth;};
int unit=0,cal=0,allocated=0,freed=0,created=0,deleted=0,reads=0,conversions=0;
int raw[]{1600,1010,100,1300,1500};
int pin=1260,claimError=0,setupError=0,calError=0,readErrorAt=0,convertError=0;
int adc_oneshot_new_unit(const adc_oneshot_unit_init_cfg_t* c,int** h){
 assert(c->unit_id==1&&c->ulp_mode==0);if(claimError)return claimError;
 ++allocated;*h=&unit;return 0;
}
int adc_oneshot_config_channel(int* h,int ch,const adc_oneshot_chan_cfg_t* c){
 assert(h==&unit&&ch==3&&c->atten==12&&c->bitwidth==12);return setupError;
}
int adc_cali_create_scheme_curve_fitting(const adc_cali_curve_fitting_config_t* c,int** h){
 assert(c->unit_id==1&&c->chan==3&&c->atten==12&&c->bitwidth==12);if(calError)return calError;
 ++created;*h=&cal;return 0;
}
int adc_oneshot_read(int* h,int ch,int* v){
 assert(h==&unit&&ch==3&&reads<5);*v=raw[reads++];return reads==readErrorAt?ESP_ERR_TIMEOUT:0;
}
int adc_cali_raw_to_voltage(int* h,int code,int* mv){
 assert(h==&cal&&code==1300&&reads==5);++conversions;*mv=pin;return convertError;
}
int adc_oneshot_del_unit(int* h){assert(h==&unit);++freed;return 0;}
int adc_cali_delete_scheme_curve_fitting(int* h){assert(h==&cal);++deleted;return 0;}
#include "power_adc.hpp"
using namespace draftor::power;
using s3app::stability::Kind;
struct {bool dirtyDisplay=false;} editorStub;
auto* app=&editorStub;
std::uint32_t ticks=0,clockUs=0;
std::uint32_t micros(){return ++clockUs;}
std::uint32_t millis(){return ticks+1;}
struct Record {Kind kind;unsigned a,b,c;};
Record trace[2]{};
unsigned records=0;
void s3app::stability::event(Kind k,unsigned a,unsigned b,unsigned c) noexcept {
 assert(records<2);trace[records++]={k,a,b,c};
}
#include "power_service.inc"
void turn(std::uint32_t now,Level level,bool request,unsigned events=2){
 ticks=now;reads=0;records=0;app->dirtyDisplay=false;serviceBattery(ticks);
 assert(records==events&&battery.level==level&&app->dirtyDisplay==request);
 if(!records){assert(!reads);return;}
 assert(trace[1].kind==Kind::PowerDisplay&&trace[1].a==unsigned(level));
 assert(trace[1].b==request&&trace[1].c==battery.lastSuccessMs);
 assert(battery.lastAttemptMs==now);
}
int main(){
 for(unsigned i=0;i<3;++i){
  int t=ThresholdMv[i];Level lo=Level(i+1),hi=Level(i+2);
  assert(classify(t-1,Level::Unknown)==lo&&classify(t,Level::Unknown)==hi);
  assert(classify(t+29,lo)==lo&&classify(t+30,lo)==hi);
  assert(classify(t-30,hi)==hi&&classify(t-31,hi)==lo);
 }
 assert(classify(4100,Level::One)==Level::Four&&classify(3400,Level::Four)==Level::One);
 std::puts("PASS three thresholds, both hysteresis edges and multi-level jumps");
 std::uint32_t t=0xffff0000u;
 claimError=ESP_ERR_NOT_FOUND;turn(t,Level::Unknown,false);
 assert(!battery.everSucceeded&&!allocated);claimError=0;
 turn(t+IntervalMs-1,Level::Unknown,false,0);
 t+=IntervalMs;assert(battery.due(t)); // wrap and defer without an attempt
 t+=500;turn(t,Level::Two,true);
 assert(reads==5&&conversions==1&&trace[0].kind==Kind::PowerSample);
 assert(trace[0].b==1300&&trace[0].c==3780&&battery.lastSuccessMs==t+1);
 ime_device::DisplaySchedule schedule;schedule.completed(t);
 assert(!schedule.due(t+32,true,false,false)&&schedule.due(t+33,true,false,false));
 assert(schedule.due(t+50,true,true,false)); // keyboard pending
 turn(t+1,Level::Two,false,0);
 pin=1266;t+=IntervalMs;turn(t,Level::Two,false);
 assert(battery.everSucceeded&&battery.lastSuccessMs==t+1&&conversions==2);
 assert(allocated==1&&created==1&&!freed&&!deleted);
 std::puts("PASS first failure, unsigned rollover, deferral, first success, 5 reads, median, 3x, scheduler and same-level reuse");
 const auto success=battery.lastSuccessMs;
 readErrorAt=3;t+=IntervalMs;turn(t,Level::Two,false);
 assert(reads==3&&conversions==2&&trace[0].kind==Kind::PowerFailure);
 readErrorAt=0;convertError=ESP_ERR_TIMEOUT;t+=IntervalMs;turn(t,Level::Two,false);
 convertError=0;raw[0]=4095;t+=IntervalMs;turn(t,Level::Two,false);
 raw[0]=1600;pin=0;t+=IntervalMs;turn(t,Level::Two,false);
 assert(battery.lastSuccessMs==success&&!battery.unavailable&&conversions==4);
 pin=1360;t+=IntervalMs;turn(t,Level::Four,true);
 assert(battery.lastSuccessMs==t+1&&allocated==1&&created==1);
 convertError=ESP_ERR_INVALID_STATE;const auto last=t+1;t+=IntervalMs;turn(t,Level::Unknown,true);
 assert(battery.unavailable&&battery.lastSuccessMs==last&&freed==1&&deleted==1);
 turn(t+IntervalMs,Level::Unknown,false,0);
 Adc bad;setupError=ESP_ERR_INVALID_ARG;assert(bad.measure().result==Result::Unavailable);
 setupError=0;calError=ESP_ERR_NOT_SUPPORTED;assert(bad.measure().result==Result::Unavailable);
 assert(allocated==freed&&created==deleted);
 std::puts("PASS no TTL, short group, conversion failure, invalid inputs, recovery, permanent fault and partial-init cleanup");
}
