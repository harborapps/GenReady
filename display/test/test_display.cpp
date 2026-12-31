#include "display_logic.h"
#include <cassert>
#include <initializer_list>
int main(){
  assert(gd::privateIP("192.168.1.2"));assert(gd::privateIP("10.0.0.1"));assert(gd::privateIP("172.31.0.6"));
  for(const auto* ip: {"8.8.8.8","172.32.0.1","192.168.1.256","192.168.1.2:80","192.168.1.2 evil",""}) assert(!gd::privateIP(ip));
  assert(!gd::fresh(false,9,0));assert(gd::fresh(true,5999,0));assert(!gd::fresh(true,6000,0));
  gd::Hold h;assert(!h.tick(true,0));assert(!h.tick(true,5000));assert(!h.tick(false,5001));
  assert(!h.tick(true,5002));assert(!h.tick(true,7001));assert(h.tick(true,7002));assert(!h.tick(true,9000));
  h.reset();assert(!h.tick(true,10000));
}
