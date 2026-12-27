#pragma once
// SPDX-License-Identifier: Apache-2.0
#if BGIME_L2_R1_TEST_ONLY
#include "tf_resources.hpp"
#include "font_port.hpp"
#include "r2_memory.hpp"
#include "hanime/user_lexicon.hpp"
namespace ime_device {
class LearningTrial;
struct Registration {
 char word[25]{},reading[56]{},source[33]{};
 uint64_t package=0;
 uint32_t id=0;
 bool local=false,alsoPc=false,formal=false,removed=false,alsoLocal=false,divergent=false;
};
class ColdWords {
 public:
  struct Boot;
  struct View;
  ColdWords();
  ~ColdWords();
  void start(Resources&);
  void step(Resources&,const s3host::FontPort&);
  bool pending() const {return bool(boot_)||recovering();}
  bool uncertain() const {return uncertain_;}
  const char* message() const {return message_;}
  const hanime::UserLexicon* view() const;
  uint64_t generation() const;
  std::shared_ptr<const void> edition()const;
  size_t resident() const;
  size_t peak() const {return peak_;}
  void retire();
  // All mutation calls require an idle body and retired ranking/selection owners.
  bool collect(Resources&,const s3host::FontPort&,LearningTrial*,std::string_view,std::string_view);
  bool erase(Resources&,const s3host::FontPort&,LearningTrial*,std::string_view,const hanime::StableLexemeKey&);
  size_t registrations() const;
  bool get(size_t,Registration&) const;
  bool usable()const{return bool(live_);}
  bool describe(std::string_view,std::string_view,bool,Registration&)const;
  bool find(std::string_view,Registration&) const;
  uint64_t reads() const;
  uint64_t readBytes() const;
  bool recovering()const{return recovery_!=Recovery::Idle;}
  void serviceRemoval(LearningTrial*);
  bool removed(const hanime::StableLexemeKey&) const;
  static const char* prefill(unsigned);
  static hanime::StableLexemeKey keyFor(std::string_view);
  static bool spell(std::string_view);
  static bool projectCode(std::string_view,size_t,char*,char*);
 private:
  std::unique_ptr<View> live_;
  std::unique_ptr<Boot> boot_;
  const char* message_="";
  enum class Recovery {Idle,Wait,Counting,Drain} recovery_=Recovery::Idle;
  uint64_t errors_=0;
  void beginRemoval();
  bool started_=false,uncertain_=false;
  size_t peak_=0;
  void finish(const char*);
  bool change(Resources&,const s3host::FontPort&,LearningTrial*,std::string_view,std::string_view,const hanime::StableLexemeKey*);
};
}
#endif
