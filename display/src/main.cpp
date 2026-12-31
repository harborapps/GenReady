#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <time.h>
#include <utility>
#include <cstring>
#include "config.h"
#include "display_logic.h"
#include "../../include/command_core.h"

namespace {
Adafruit_ST7789 tft(TFT_CS,TFT_DC,TFT_RST);
JsonDocument data;
bool valid=false, dirty=true, autoRotate=true;
uint32_t received=0,lastPoll=0,lastPage=0,lastButton=0,actionStart=0,lastHoldSample=0;
uint8_t page=0,action=0;
bool pageDown=false,actionDown=false;
gd::Hold hold;
String result="No requests sent";
const char* actions[]={"start","stop","exercise"};
constexpr uint16_t bg=0x10c3, panel=0x2125, green=0x7ef4, white=0xffff, muted=0xa534, amber=0xfd86;
constexpr uint8_t commandPage=5;
bool online(){return WiFi.status()==WL_CONNECTED && gd::fresh(valid,millis(),received);}
bool configured(){return gd::privateIP(GENREADY_DISPLAY_HOST)&&GENREADY_DISPLAY_PORT>0&&GENREADY_DISPLAY_PORT<=65535;}
String url(const char* path){return "http://"+String(GENREADY_DISPLAY_HOST)+":"+String(GENREADY_DISPLAY_PORT)+path;}
String clipped(String s,size_t n){s.replace("\n"," ");s.replace("\r"," ");if(s.length()>n)s=s.substring(0,n-3)+"...";return s;}
String field(const char* key) {
  if(!online())return "--";
  JsonVariantConst v=data[key];
  if(v.isNull())return "--";
  if(v.is<bool>())return v.as<bool>()?"Yes":"No";
  if(v.is<const char*>()) {
    String s=v.as<const char*>();s.replace("_"," ");return s;
  }
  String s;serializeJson(v,s);return s;
}
String volts(const char* key) {
  if(!online()||!data[key].is<float>())return "--";
  float v=data[key].as<float>();return isfinite(v)?String(v,2)+" V":"--";
}
String date(const char* key){
  if(!online()||!data[key].is<uint64_t>())return "--";
  uint64_t sec=data[key].as<uint64_t>();
  if(!sec||sec>4102444800ULL)return "Not available";
  time_t stamp=static_cast<time_t>(sec);struct tm tm{};
  if(!gmtime_r(&stamp,&tm))return "Not available";
  char buf[24];strftime(buf,sizeof(buf),"%Y-%m-%d %H:%MZ",&tm);return String(buf);
}
void text(int x,int y,const String& s,uint16_t color=white,uint8_t size=1){
  tft.setCursor(x,y);tft.setTextColor(color);tft.setTextSize(size);tft.print(s);
}
void row(int y,const String& label,const String& v){
  tft.fillRoundRect(8,y,224,44,5,panel);text(14,y+4,label,muted);
  text(14,y+19,clipped(v,18),white,2);
}
void compact(int y,const String& label,const String& v){
  text(10,y,clipped(label,19),muted);text(10,y+12,clipped(v,36),white);
  tft.drawFastHLine(9,y+25,221,panel);
}
bool canCommand(){
  if(!online()||!gr::validToken(GENREADY_DISPLAY_TOKEN) || !data["commands_enabled"].as<bool>() ||
     strcmp(data["source"]|"","simulation")||strcmp(data["command_mode"]|"","simulation"))return false;
  return action==1?strcmp(data["engine"]|"","running")==0:
    strcmp(data["engine"]|"","stopped")==0&&strcmp(data["start_precheck"]|"","ready")==0;
}
void draw(){
  tft.fillScreen(bg);tft.setTextWrap(false);
  text(9,8,"Gen",white,2);text(45,8,"Ready",green,2);
  text(153,10,online()?"ONLINE":"OFFLINE",online()?green:amber,1);
  tft.drawFastHLine(8,32,224,muted);
  text(9,41,online()?(strcmp(data["source"]|"","simulation")==0?"SIMULATION":"MONITOR"):"NO FRESH DATA",
       online()&&strcmp(data["source"]|"","monitor")==0?green:amber,1);
  text(9,57,page==0?"Overview":page==1?"Batteries":page==2?"AC output":page==3?"Exercise":page==4?"Diagnostics":"Commands",white,2);
  switch(page){
    case 0: {
      String runtime="--";if(online()&&data["runtime_seconds"].is<uint64_t>())runtime=String(data["runtime_seconds"].as<double>()/3600.0,2)+" h";
      row(85,"ENGINE",field("engine"));row(135,"TRACKED RUNTIME",runtime);
      row(185,"EXERCISE",field("exercise_status"));row(235,"STARTER",volts("starter_v"));break;
    }
    case 1:
      row(85,"STARTER BATTERY",volts("starter_v"));row(135,"STARTER BOOT MIN",volts("starter_min_v"));
      row(185,"BUFFER BANK",volts("buffer_v"));row(235,"BUFFER BOOT MIN",volts("buffer_min_v"));break;
    case 2:
      row(85,"L1 - NEUTRAL RMS",volts("l1_v"));row(135,"L2 - NEUTRAL RMS",volts("l2_v"));
      text(10,200,"Individual AC legs only",muted);text(10,216,"No inferred line-line voltage",muted);
      text(10,244,"Voltage is not proof of safety.",amber);break;
    case 3:
      compact(82,"EXERCISE STATUS",field("exercise_status"));
      compact(112,"INTERVAL DAYS",field("exercise_days"));
      compact(142,"LAST CONFIRMED (UTC)",date("last_exercise_epoch"));
      compact(172,"RUN OBSERVED",field("observed_run"));
      compact(202,"RECORD STORAGE",field("storage_ok"));
      compact(232,"GENSET CLOCK (UTC)",date("clock_epoch"));break;
    case 4:
      compact(82,"FIRMWARE",field("version"));compact(112,"BOOT ID",field("boot_id"));
      compact(142,"CALIBRATED",field("calibrated"));compact(172,"SOURCE",field("source"));
      compact(202,"RUNTIME SECONDS",field("runtime_seconds"));compact(232,"COMMAND MODE",field("command_mode"));break;
    default:
      compact(82,"COMMANDS ENABLED",field("commands_enabled"));compact(112,"START PRECHECK",field("start_precheck"));
      compact(142,"LAST COMMAND",field("last_command"));compact(172,"LAST REQUEST RESULT",clipped(result,35));
      row(206,"SELECTED REQUEST",actions[action]);
      text(9,260,canCommand()?"Hold ACTION 2s to confirm":"Request unavailable",canCommand()?green:amber);
      text(9,274,"SIMULATION ONLY",amber);break;
  }
  tft.drawFastHLine(8,292,224,muted);
  text(9,304,page==commandPage?"PAGE next | ACTION select/hold":"PAGE next | ACTION auto toggle",muted);
}
bool request(const char* actionName=nullptr){
  if(!configured()||WiFi.status()!=WL_CONNECTED)return false;
  WiFiClient client;HTTPClient http;
  http.setConnectTimeout(1500);http.setTimeout(2000);
  http.setFollowRedirects(HTTPC_DISABLE_FOLLOW_REDIRECTS);
  if(!http.begin(client,url(actionName?"/api/command":"/api/status")))return false;
  int code;
  if(actionName){
    http.addHeader("Content-Type","application/json");
    http.addHeader("Authorization","Bearer "+String(GENREADY_DISPLAY_TOKEN));
    code=http.POST("{\"action\":\""+String(actionName)+"\"}");
  }else code=http.GET();
  int len=http.getSize();
  if(len<1||len>8192){
    http.end();
    if(actionName)result="Unknown response; check status";
    return false;
  }
  String body=http.getString();http.end();
  if(body.length()!=static_cast<unsigned>(len)){
    if(actionName)result="Incomplete response; check status";
    return false;
  }
  JsonDocument next;
  if(deserializeJson(next,body)||!next.is<JsonObject>()){
    if(actionName)result="Invalid response; check status";
    return false;
  }
  if(actionName){
    const char* response=next["result"]|"unknown";
    result=String(code==200?"Accepted: ":"Rejected: ")+response;
    result.replace("_"," ");return code==200;
  }
  if(code!=200)return false;
  const char* source=next["source"]|"",*engine=next["engine"]|"";
  if((strcmp(source,"simulation")&&strcmp(source,"monitor"))||
      (strcmp(engine,"running")&&strcmp(engine,"stopped")&&strcmp(engine,"unknown")))return false;
  data=std::move(next);received=millis();return true;
}
void nextPage(){
  page=(page+1)%6;lastPage=millis();hold.reset();dirty=true;
}
}
void setup(){
  Serial.begin(115200);
  pinMode(PAGE_BUTTON,INPUT_PULLUP);pinMode(ACTION_BUTTON,INPUT_PULLUP);
  SPI.begin(TFT_SCK,-1,TFT_MOSI,TFT_CS);
  tft.init(240,320);tft.setRotation(0);draw();
  if(configured()&&strlen(GENREADY_DISPLAY_SSID)){
    WiFi.mode(WIFI_STA);WiFi.setAutoReconnect(true);
    WiFi.begin(GENREADY_DISPLAY_SSID,GENREADY_DISPLAY_PASSWORD);
  }else Serial.println("Configure private IP and Wi-Fi in ignored local_config.h");
}
void loop(){
  uint32_t now=millis();
  bool p=digitalRead(PAGE_BUTTON)==LOW,a=digitalRead(ACTION_BUTTON)==LOW;
  if(p&&!pageDown&&now-lastButton>=150){lastButton=now;nextPage();}
  pageDown=p;
  if(page==commandPage){
    if(a&&!actionDown){actionStart=now;lastHoldSample=now;}
    if(a && now-lastHoldSample>250)hold.reset(); // no unattended long press across blocking operations
    if(a)lastHoldSample=now;
    if(hold.tick(a,now)){
      if(canCommand()){
        result="Sending one request";draw();
        if(!request(actions[action])&&result=="Sending one request")result="Outcome unknown; check status";
        valid=false;lastPoll=millis()-POLL_MS;dirty=true;
      }else {result="Unavailable";dirty=true;}
    }
    if(!a&&actionDown&&now-actionStart>=50&&now-actionStart<1800){
      action=(action+1)%3;dirty=true;
    }
  }else if(a&&!actionDown){autoRotate=!autoRotate;lastPage=now;dirty=true;}
  actionDown=a;
  if(valid&&!gd::fresh(true,now,received)){valid=false;dirty=true;}
  // Avoid blocking polling during a deliberate long press.
  if(now-lastPoll>=POLL_MS&&!(page==commandPage&&a)){
    lastPoll=now;valid=request();if(!valid)data.clear();dirty=true;
  }
  if(autoRotate&&page<commandPage&&now-lastPage>=ROTATE_MS){
    page=(page+1)%commandPage;lastPage=now;dirty=true;
  }
  if(dirty){draw();dirty=false;}
  delay(20);
}
