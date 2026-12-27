#pragma once
#include "board_config.hpp"
#if DRAFTOR_POWER_L1
#include "power_l1.hpp"
#include <esp_adc/adc_oneshot.h>
#include <esp_adc/adc_cali.h>
#include <esp_adc/adc_cali_scheme.h>
#include <soc/adc_channel.h>

namespace draftor::power {
static_assert(ADC1_CHANNEL_3_GPIO_NUM==4,"Check Waveshare VBAT divider pin");

// Sole owner in deviceLoop. Keep the configured ADC and calibration for
// subsequent groups. Never take over an existing owner's unit.
class Adc {
 adc_oneshot_unit_handle_t unit_=nullptr;
 adc_cali_handle_t cal_=nullptr;

 esp_err_t prepare() noexcept {
  if(!unit_){
   adc_oneshot_unit_init_cfg_t cfg{};
   cfg.unit_id=ADC_UNIT_1;
   cfg.ulp_mode=ADC_ULP_MODE_DISABLE;
   auto err=adc_oneshot_new_unit(&cfg,&unit_);
   if(err!=ESP_OK){unit_=nullptr;return err;}
   adc_oneshot_chan_cfg_t channel{};
   channel.atten=ADC_ATTEN_DB_12;
   channel.bitwidth=ADC_BITWIDTH_12;
   err=adc_oneshot_config_channel(unit_,ADC_CHANNEL_3,&channel);
   if(err!=ESP_OK){release();return err;}
  }
  if(!cal_){
   adc_cali_curve_fitting_config_t cfg{};
   cfg.unit_id=ADC_UNIT_1;
   cfg.chan=ADC_CHANNEL_3;
   cfg.atten=ADC_ATTEN_DB_12;
   cfg.bitwidth=ADC_BITWIDTH_12;
   auto err=adc_cali_create_scheme_curve_fitting(&cfg,&cal_);
   if(err!=ESP_OK){cal_=nullptr;return err;}
  }
  return ESP_OK;
 }
 void release() noexcept {
  if(cal_){adc_cali_delete_scheme_curve_fitting(cal_);cal_=nullptr;}
  if(unit_){adc_oneshot_del_unit(unit_);unit_=nullptr;}
 }
 Reading failure(esp_err_t err) noexcept {
  // Invalid fixed configuration, unsupported calibration/eFuse or an
  // unregistered scheme cannot be healed by a new sample in this boot.
  if(err==ESP_ERR_INVALID_ARG||err==ESP_ERR_NOT_SUPPORTED||err==ESP_ERR_INVALID_STATE){
   release();
   return {Result::Unavailable,0,0,err};
  }
  return {Result::RetryLater,0,0,err};
 }
 public:
 Adc()=default;
 Adc(const Adc&)=delete;
 Adc& operator=(const Adc&)=delete;
 Reading measure() noexcept {
  auto err=prepare();
  if(err!=ESP_OK)return failure(err);
  int sorted[5];
  for(int i=0;i<5;++i){
   int sample=0;
   err=adc_oneshot_read(unit_,ADC_CHANNEL_3,&sample);
   if(err!=ESP_OK)return failure(err);
   if(sample<=0||sample>=4095)return failure(ESP_ERR_INVALID_RESPONSE);
   int j=i;
   while(j&&sorted[j-1]>sample){sorted[j]=sorted[j-1];--j;}
   sorted[j]=sample;
  }
  int pinMv=0;
  err=adc_cali_raw_to_voltage(cal_,sorted[2],&pinMv);
  if(err!=ESP_OK)return failure(err);
  if(pinMv<=0||pinMv>3100)return failure(ESP_ERR_INVALID_RESPONSE);
  return {Result::Valid,sorted[2],pinMv*3,0};
 }
};
}
#endif
