#pragma once
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <math.h>
#include "core.h"

namespace gr {
enum class Action { Start, Stop, Exercise, Invalid };
inline Action actionFrom(const char* action) {
  if (!action) return Action::Invalid;
  if (!strcmp(action,"start")) return Action::Start;
  if (!strcmp(action,"stop")) return Action::Stop;
  if (!strcmp(action,"exercise")) return Action::Exercise;
  return Action::Invalid;
}
inline bool validToken(const char* token) {
  if (!token) return false;
  size_t n=strlen(token);
  if(n<32 || n>96) return false;
  for(size_t i=0;i<n;i++) {
    const char c=token[i];
    if(!((c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9')||c=='-'||c=='_')) return false;
  }
  return true;
}
inline bool authorized(const char* token,const char* header) {
  if(!validToken(token)||!header||strncmp(header,"Bearer ",7)) return false;
  header+=7; size_t n=strlen(token);
  if(strlen(header)!=n) return false;
  unsigned char mismatch=0;
  for(size_t i=0;i<n;i++) mismatch |= static_cast<unsigned char>(token[i]^header[i]);
  return mismatch==0;
}
// These voltage bounds are SIMULATOR FIXTURES, never equipment limits.
struct Precheck {
  bool simulation=false, enabled=false, sampleFresh=false, storageOk=false;
  Engine engine=Engine::Unknown;
  float starter=NAN, buffer=NAN;
};
inline const char* check(const Precheck& p,Action a) {
  if(!p.simulation) return "live_controller_not_commissioned";
  if(!p.enabled) return "commands_not_configured";
  if(a==Action::Invalid) return "invalid_command";
  if(!p.sampleFresh||p.engine==Engine::Unknown) return "engine_status_unavailable";
  if(a==Action::Stop) return p.engine==Engine::Running?"ready":"engine_not_running";
  if(p.engine!=Engine::Stopped) return "engine_not_stopped";
  if(!p.storageOk) return "storage_unavailable";
  if(!isfinite(p.starter)||!isfinite(p.buffer)) return "battery_readings_unavailable";
  if(p.starter<12.0f||p.starter>15.0f||p.buffer<24.0f||p.buffer>29.0f) return "simulated_battery_check_failed";
  return "ready";
}
struct DemoControl {
  bool manual=false, running=false, exercise=false;
  uint32_t exerciseStarted=0;
  void apply(Action a,uint32_t now) {
    if(a==Action::Invalid) return;
    manual=true; running=a!=Action::Stop; exercise=a==Action::Exercise;
    if(exercise) exerciseStarted=now;
  }
  bool state(uint32_t now) {
    if(!manual) return ((now/1000)%120)>=60;
    if(exercise && now-exerciseStarted>=30000) {running=false; exercise=false;}
    return running;
  }
};
}
