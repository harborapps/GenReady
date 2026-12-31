#include "command_core.h"
#include <cassert>
#include <cstring>
using namespace gr;
int main() {
  const char* token="abcdefghijklmnopqrstuvwx12345678";
  assert(validToken(token)); assert(!validToken("short"));
  assert(authorized(token,"Bearer abcdefghijklmnopqrstuvwx12345678"));
  assert(!authorized(token,"Bearer abcdefghijklmnopqrstuvwx12345679"));
  assert(!authorized(token,"Bearer short")); assert(!authorized(token,nullptr));
  Precheck p;
  p.enabled=true;p.sampleFresh=true;p.storageOk=true;p.engine=Engine::Stopped;p.starter=12.7;p.buffer=25.6;
  assert(!strcmp(check(p,Action::Start),"live_controller_not_commissioned"));
  p.simulation=true;
  assert(!strcmp(check(p,Action::Start),"ready"));
  assert(!strcmp(check(p,Action::Exercise),"ready"));
  p.sampleFresh=false;assert(strcmp(check(p,Action::Start),"ready"));p.sampleFresh=true;
  p.starter=NAN;assert(strcmp(check(p,Action::Start),"ready"));p.starter=12.7;
  p.engine=Engine::Running;
  assert(strcmp(check(p,Action::Start),"ready"));
  assert(!strcmp(check(p,Action::Stop),"ready"));
  p.engine=Engine::Stopped;p.storageOk=false;assert(strcmp(check(p,Action::Exercise),"ready"));
  DemoControl d;
  assert(!d.state(0));assert(d.state(61000));
  d.apply(Action::Start,0);assert(d.state(120000));
  d.apply(Action::Stop,0);assert(!d.state(120000));
  d.apply(Action::Exercise,UINT32_MAX-1000);
  assert(d.state(5000)); assert(!d.state(30000));
}
