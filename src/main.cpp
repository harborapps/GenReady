#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>
#include <time.h>
#include <initializer_list>
#include <cstring>
#include <esp_system.h>
#include "config.h"
#include "core.h"
#include "dashboard_generated.h"

namespace {
constexpr bool demo = GENREADY_DEMO != 0;
WebServer server(80);
Preferences prefs;
gr::Runtime runtime;
struct State { uint64_t runtimeMs = 0, lastExercise = 0; };
State saved;
bool storageOk = false, persistenceReady = false, runObserved = false;
uint64_t observedRunMs = 0;
uint32_t previousSample = 0, previousSave = 0, bootId = 0;
gr::Engine engine = gr::Engine::Unknown;
float startV = NAN, bufferV = NAN, l1V = NAN, l2V = NAN;
float minStart = NAN, minBuffer = NAN;
String serialLine;
bool serialOverflow = false;

const char* engineName() {
  switch (engine) {
    case gr::Engine::Running: return "running";
    case gr::Engine::Stopped: return "stopped";
    default: return "unknown";
  }
}
uint64_t epoch() {
  time_t t = time(nullptr);
  return t > 0 && gr::validClock(uint64_t(t)) ? uint64_t(t) : 0;
}
void persist() {
  if (!persistenceReady) { storageOk = false; return; }
  State next; next.runtimeMs = runtime.ms; next.lastExercise = saved.lastExercise;
  storageOk = prefs.putBytes("state", &next, sizeof(next)) == sizeof(next);
}
float measure(const config::Channel &ch) {
  if (!GENREADY_CALIBRATED) return NAN;
  float sum = 0;
  for (int i = 0; i < 8; ++i) {
    float mv = analogReadMilliVolts(ch.pin);
    if (mv < ch.lowMv || mv > ch.highMv) return NAN;
    sum += mv;
  }
  return gr::convert(sum / 8.0f, ch.lowMv, ch.highMv, ch.lowValue, ch.highValue);
}
void minTrack(float &m, float value) {
  if (isfinite(value) && (!isfinite(m) || value < m)) m = value;
}
void sample(uint32_t now) {
  gr::Engine previous = engine;
  if (demo) {
    // Repeating 2-minute illustrative run. Never drives physical outputs.
    bool running = ((now / 1000) % 120) >= 60;
    engine = running ? gr::Engine::Running : gr::Engine::Stopped;
    startV = running ? 14.1f : 12.7f;
    bufferV = running ? 28.0f : 25.6f;
    l1V = running ? 120.1f : 0.0f;
    l2V = running ? 119.8f : 0.0f;
  } else if (GENREADY_CALIBRATED) {
    engine = gr::contacts(digitalRead(config::runContact) == LOW,
                         digitalRead(config::stoppedContact) == LOW);
    startV = measure(config::startBattery);
    bufferV = measure(config::bufferBattery);
    l1V = measure(config::acL1); l2V = measure(config::acL2);
  } else {
    engine = gr::Engine::Unknown;
    startV = bufferV = l1V = l2V = NAN;
  }
  uint64_t before = runtime.ms;
  runtime.tick(now, engine);
  if (engine == gr::Engine::Running) observedRunMs += runtime.ms - before;
  if (engine == gr::Engine::Unknown) { observedRunMs = 0; runObserved = false; }
  if (previous == gr::Engine::Running && engine == gr::Engine::Stopped) {
    // Require at least 15 seconds of observed run; operator still verifies
    // that a full prescribed exercise and inspection actually occurred.
    runObserved = observedRunMs >= 15000;
    observedRunMs = 0;
    persist();
  }
  minTrack(minStart, startV); minTrack(minBuffer, bufferV);
}
String jsonFloat(float v) { return isfinite(v) ? String(v, 2) : String("null"); }
String u64(uint64_t n) {
  char buf[24]; snprintf(buf,sizeof(buf),"%llu",static_cast<unsigned long long>(n));
  return String(buf);
}
String statusJson() {
  uint64_t now = epoch();
  auto due = gr::exerciseDue(now, saved.lastExercise, config::exerciseDays);
  const char* dueName = due == gr::Due::Due ? "due" :
    due == gr::Due::Scheduled ? "scheduled" : "clock_unknown";
  String s; s.reserve(768);
  s += "{\"version\":\"0.1.0\",\"source\":\""; s += demo ? "simulation" : "monitor";
  s += "\",\"calibrated\":"; s += GENREADY_CALIBRATED ? "true" : "false";
  s += ",\"engine\":\""; s += engineName(); s += "\"";
  s += ",\"boot_id\":" + String(bootId);
  s += ",\"runtime_seconds\":" + u64(runtime.ms/1000);
  s += ",\"starter_v\":" + jsonFloat(startV);
  s += ",\"buffer_v\":" + jsonFloat(bufferV);
  s += ",\"l1_v\":" + jsonFloat(l1V);
  s += ",\"l2_v\":" + jsonFloat(l2V);
  s += ",\"starter_min_v\":" + jsonFloat(minStart);
  s += ",\"buffer_min_v\":" + jsonFloat(minBuffer);
  s += ",\"clock_epoch\":" + u64(now);
  s += ",\"last_exercise_epoch\":" + u64(saved.lastExercise);
  s += ",\"exercise_days\":" + String(config::exerciseDays);
  s += ",\"exercise_status\":\""; s += dueName; s += "\"";
  s += ",\"storage_ok\":"; s += storageOk ? "true" : "false";
  s += ",\"observed_run\":"; s += runObserved ? "true" : "false";
  s += "}";
  return s;
}
void command(const String &line) {
  if (line == "status") { Serial.println(statusJson()); return; }
  if (line == "record-exercise") {
    // Explicit operator confirmation only; no actuation or automated test.
    uint64_t now = epoch();
    if (!gr::canRecordExercise(now, engine, runObserved) ||
        (saved.lastExercise && now < saved.lastExercise)) {
      Serial.println("Rejected: needs valid time and completed observed run."); return;
    }
    uint64_t previous = saved.lastExercise;
    saved.lastExercise = now;
    persist();
    if (!storageOk) { saved.lastExercise = previous; Serial.println("Not saved."); return; }
    runObserved = false;
    Serial.println("Operator exercise confirmation saved.");
    return;
  }
  Serial.println("Commands: status | record-exercise (after operator verification)");
}
void serialPoll() {
  while (Serial.available()) {
    char c = static_cast<char>(Serial.read());
    if (c == '\n') {
      if (!serialOverflow) { serialLine.trim(); if (serialLine.length()) command(serialLine); }
      serialLine = ""; serialOverflow = false;
    } else if (c != '\r') {
      if (serialLine.length() < 63 && !serialOverflow) serialLine += c;
      else serialOverflow = true;
    }
  }
}
}
void setup() {
  Serial.begin(115200);
  bootId = esp_random();
  persistenceReady = prefs.begin(demo ? "gr-demo" : "gr-monitor", false);
  storageOk = persistenceReady;
  if (storageOk && prefs.isKey("state")) {
    storageOk = prefs.getBytesLength("state") == sizeof(saved) &&
                prefs.getBytes("state", &saved, sizeof(saved)) == sizeof(saved);
    if (!storageOk) { saved = {}; persistenceReady = false; } // preserve corrupt record
  }
  runtime.ms = saved.runtimeMs;
  if (!demo && GENREADY_CALIBRATED) {
    pinMode(config::runContact, INPUT_PULLUP); pinMode(config::stoppedContact, INPUT_PULLUP);
    analogReadResolution(12);
    for (auto ch : {config::startBattery, config::bufferBattery, config::acL1, config::acL2})
      analogSetPinAttenuation(ch.pin, ADC_11db);
  }
  if (strlen(GENREADY_WIFI_SSID) > 0) {
    WiFi.mode(WIFI_STA);
    WiFi.setAutoReconnect(true);
    WiFi.begin(GENREADY_WIFI_SSID, GENREADY_WIFI_PASSWORD);
    configTime(0, 0, GENREADY_NTP);
    server.on("/", HTTP_GET, []() {
      server.sendHeader("Cache-Control","no-store");
      server.send_P(200, "text/html; charset=utf-8", DASHBOARD);
    });
    server.on("/api/status", HTTP_GET, []() {
      server.sendHeader("Cache-Control","no-store");
      server.send(200,"application/json",statusJson());
    });
    server.onNotFound([](){server.send(404,"text/plain","Not found");});
    server.begin();
  } else WiFi.mode(WIFI_OFF);
  sample(millis());
  Serial.println("GenReady monitor only. Enter status for JSON.");
}
void loop() {
  uint32_t now = millis();
  if (now-previousSample >= config::sampleMs) {
    previousSample = now; sample(now);
  }
  if (now-previousSave >= config::checkpointMs) {
    previousSave = now;
    if (runtime.ms != saved.runtimeMs) {
      persist();
      if (storageOk) saved.runtimeMs = runtime.ms;
    }
  }
  static bool wasConnected = false;
  bool connected = WiFi.status() == WL_CONNECTED;
  if (connected && !wasConnected) Serial.println(WiFi.localIP());
  wasConnected = connected;
  if (connected) server.handleClient();
  serialPoll();
  delay(5);
}
