#pragma once
#include <stdint.h>
#include <stddef.h>
#include <string.h>
namespace gd {
inline bool fresh(bool valid,uint32_t now,uint32_t received) {
  return valid && now-received<6000;
}
// Private IPv4 literal check, no trailing characters.
inline bool privateIP(const char* text) {
  if(!text||!*text)return false;
  unsigned octets[4]={};
  const char* p=text;
  for(unsigned i=0;i<4;i++){
    unsigned digits=0;
    while(*p>='0'&&*p<='9'){
      if(++digits>3)return false;
      octets[i]=octets[i]*10+unsigned(*p++-'0');
      if(octets[i]>255)return false;
    }
    if(!digits)return false;
    if(i<3){if(*p!='.')return false;++p;}
  }
  return !*p && (octets[0]==10 || (octets[0]==172&&octets[1]>=16&&octets[1]<=31) ||
      (octets[0]==192&&octets[1]==168));
}
struct Hold {
  bool pressed=false, fired=false, armed=false;
  uint32_t since=0;
  // Starts disarmed, must observe release even after boot or page entry.
  void reset(){pressed=false;fired=false;armed=false;}
  bool tick(bool down,uint32_t now) {
    if(!down){pressed=false;fired=false;armed=true;return false;}
    if(!armed)return false;
    if(!pressed){pressed=true;since=now;return false;}
    if(!fired && now-since>=2000){fired=true;return true;}
    return false;
  }
};
}
