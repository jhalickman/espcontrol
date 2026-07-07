#pragma once
#ifdef USE_ARDUINO

#include "esphome/core/component.h"
#include "esphome/core/log.h"
#include "esphome/components/touchscreen/touchscreen.h"
#include <M5Unified.h>

namespace esphome {
namespace m5papers3_touch {

static const char *const TAG = "m5papers3_touch";

class M5PaperS3Touchscreen : public touchscreen::Touchscreen, public PollingComponent {
 public:
  void setup() override {
    // M5Unified was already initialised by M5PaperS3Display::setup() which
    // runs at HARDWARE priority. Touch is ready when M5.begin() completes.
    ESP_LOGI(TAG, "M5PaperS3 touchscreen ready (GT911 via M5Unified)");
  }

  void dump_config() override {
    LOG_TOUCHSCREEN("", "M5PaperS3Touchscreen", this);
    ESP_LOGCONFIG(TAG, "  Driver: GT911 via M5Unified");
  }

 protected:
  // ESPHome calls update_touches() on every poll interval.
  // Report each active contact; the base class handles release detection
  // and dispatches on_touch / on_release callbacks.
  void update_touches() override {
    // M5.update() refreshes all peripherals (touch, IMU, power, …).
    // Calling it here is safe even if the display component also calls it
    // because M5Unified debounces redundant updates within a single loop tick.
    M5.update();

    uint8_t count = static_cast<uint8_t>(M5.Touch.getCount());
    for (uint8_t i = 0; i < count; i++) {
      auto detail = M5.Touch.getDetail(i);
      // m5::touch_state_t::touch is the bitmask for an active press.
      if (detail.state & m5::touch_state_t::touch) {
        this->add_raw_touch_position_(i, detail.x, detail.y);
      }
    }
  }
};

}  // namespace m5papers3_touch
}  // namespace esphome

#endif  // USE_ARDUINO
