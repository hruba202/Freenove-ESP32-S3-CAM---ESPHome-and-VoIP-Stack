#pragma once
#include <cstdint>

namespace contact_camera {
// Authentication/configuration errors must not be retried automatically.
constexpr bool permanent_error(int status) {
  return (status >= 300 && status < 500 && status != 408 && status != 429);
}
constexpr uint32_t retry_delay(unsigned failures) {
  return failures <= 1 ? 5000 : failures == 2 ? 10000 : failures == 3 ? 20000 : 30000;
}
constexpr bool delay_elapsed(uint32_t now, uint32_t since, uint32_t wait) {
  return static_cast<uint32_t>(now - since) >= wait;
}
struct RetryState {
  unsigned failures{0};
  uint32_t since{0};
  uint32_t wait{0};
  bool blocked{false};
  void reset() { failures = 0; wait = 0; blocked = false; }
  void fail(int status, uint32_t now) {
    blocked = permanent_error(status);
    if (failures < 4) ++failures;
    since = now;
    wait = retry_delay(failures);
  }
  bool ready(uint32_t now) const { return !blocked && delay_elapsed(now, since, wait); }
};
// Regression checks also run during the normal firmware compilation.
static_assert(permanent_error(401) && permanent_error(403) && permanent_error(404));
static_assert(!permanent_error(-1) && !permanent_error(200) && !permanent_error(503));
static_assert(!permanent_error(408) && !permanent_error(429));
static_assert(retry_delay(1) == 5000 && retry_delay(2) == 10000 && retry_delay(3) == 20000);
static_assert(retry_delay(4) == 30000 && retry_delay(100) == 30000);
static_assert(!delay_elapsed(4999, 0, 5000) && delay_elapsed(5000, 0, 5000));
static_assert(delay_elapsed(4999, UINT32_MAX, 5000)); // millis() rollover
}  // namespace contact_camera
