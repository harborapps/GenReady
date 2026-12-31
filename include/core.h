#pragma once
#include <stdint.h>
#include <math.h>

namespace gr {
enum class Engine { Unknown, Stopped, Running };
inline Engine contacts(bool run, bool stopped) {
  if (run == stopped) return Engine::Unknown;
  return run ? Engine::Running : Engine::Stopped;
}
inline float convert(float mv, float loMv, float hiMv, float lo, float hi) {
  if (!isfinite(mv) || !(hiMv > loMv) || mv < loMv || mv > hiMv) return NAN;
  return lo + (mv - loMv) / (hiMv - loMv) * (hi - lo);
}
struct Runtime {
  uint64_t ms = 0;
  uint32_t prev = 0;
  Engine prior = Engine::Unknown;
  bool initialized = false;
  void tick(uint32_t now, Engine e) {
    if (initialized) {
      uint32_t elapsed = now - prev; // rollover-safe
      // Count only uninterrupted samples known running at both ends.
      if (elapsed <= 3000 && e == Engine::Running && prior == Engine::Running)
        ms += elapsed;
    }
    prior = e; prev = now; initialized = true;
  }
};
constexpr uint64_t minEpoch = 1704067200ULL;
constexpr uint64_t maxEpoch = 4102444800ULL; // 2100
inline bool validClock(uint64_t t) { return t >= minEpoch && t <= maxEpoch; }
enum class Due { ClockUnknown, Due, Scheduled };
inline Due exerciseDue(uint64_t now, uint64_t last, uint32_t days) {
  if (!validClock(now) || (last && (!validClock(last) || last > now)))
    return Due::ClockUnknown;
  if (!last) return Due::Due; // no past exercise has been confirmed
  return now - last >= uint64_t(days) * 86400 ? Due::Due : Due::Scheduled;
}
// A maintenance acknowledgement never starts an engine. A human verifies a run.
inline bool canRecordExercise(uint64_t now, Engine e, bool runObserved) {
  return validClock(now) && e == Engine::Stopped && runObserved;
}
}
