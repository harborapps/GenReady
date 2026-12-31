#include "core.h"
#include <cassert>
#include <cstdio>
int main() {
  using namespace gr;
  assert(contacts(true,false)==Engine::Running);
  assert(contacts(false,true)==Engine::Stopped);
  assert(contacts(false,false)==Engine::Unknown);
  assert(contacts(true,true)==Engine::Unknown);
  assert(fabs(convert(1350,300,2400,0,36)-18)<0.001);
  assert(isnan(convert(299,300,2400,0,36)));
  assert(isnan(convert(2401,300,2400,0,36)));
  assert(isnan(convert(500,500,500,0,36)));
  Runtime rt;
  rt.tick(1000,Engine::Stopped);
  rt.tick(2000,Engine::Running);
  rt.tick(3000,Engine::Running);
  rt.tick(4000,Engine::Unknown);
  rt.tick(5000,Engine::Running);
  rt.tick(10000,Engine::Running);
  assert(rt.ms==1000);
  rt.tick(11000,Engine::Running); assert(rt.ms==2000);
  Runtime wrap; wrap.tick(UINT32_MAX-499,Engine::Running);
  wrap.tick(500,Engine::Running); assert(wrap.ms==1000);
  constexpr uint64_t t=1800000000ULL;
  assert(exerciseDue(0,t,14)==Due::ClockUnknown);
  assert(exerciseDue(t,t+1,14)==Due::ClockUnknown);
  assert(exerciseDue(t,0,14)==Due::Due);
  assert(exerciseDue(t+14*86400-1,t,14)==Due::Scheduled);
  assert(exerciseDue(t+14*86400,t,14)==Due::Due);
  assert(!canRecordExercise(t,Engine::Running,true));
  assert(!canRecordExercise(t,Engine::Stopped,false));
  assert(canRecordExercise(t,Engine::Stopped,true));
  puts("GenReady core tests passed");
}
