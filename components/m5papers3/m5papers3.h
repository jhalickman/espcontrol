#pragma once
#ifdef USE_ARDUINO

#include "esphome/core/component.h"
#include "esphome/core/log.h"
#include "esphome/components/display/display.h"
#include <M5Unified.h>

namespace esphome {
namespace m5papers3 {

static const char *const TAG = "m5papers3";

class M5PaperS3Display : public display::Display, public PollingComponent {
 public:
  // --------------------------------------------------------------------
  // ESPHome lifecycle
  // --------------------------------------------------------------------
  float get_setup_priority() const override { return setup_priority::HARDWARE; }

  void setup() override {
    auto cfg = M5.config();
    M5.begin(cfg);
    // Portrait native orientation: 540 wide × 960 tall.
    M5.Display.setRotation(0);
    this->initialized_ = true;
    ESP_LOGI(TAG, "M5PaperS3 display initialised (%d×%d)", M5.Display.width(), M5.Display.height());
  }

  void update() override {
    // Triggered by ESPHome's polling interval (set to "never"; LVGL drives
    // updates via draw_pixels_at instead).
  }

  void dump_config() override {
    LOG_DISPLAY("", "M5PaperS3 (ED047TC1 e-paper via M5Unified)", this);
    ESP_LOGCONFIG(TAG, "  Resolution: %d×%d", get_width_internal(), get_height_internal());
    ESP_LOGCONFIG(TAG, "  Full update every: %u frames", this->full_update_every_);
  }

  // --------------------------------------------------------------------
  // Display dimensions
  // --------------------------------------------------------------------
  int get_width_internal() override { return 540; }
  int get_height_internal() override { return 960; }

  display::DisplayType get_display_type() override {
    return display::DisplayType::DISPLAY_TYPE_GRAYSCALE;
  }

  // --------------------------------------------------------------------
  // Busy state — ESPHome's LVGL component polls this to know when the
  // e-paper controller has finished refreshing before the next frame.
  // --------------------------------------------------------------------
  bool is_busy() override { return this->initialized_ && M5.Display.displayBusy(); }

  // --------------------------------------------------------------------
  // Pixel writing — called by LVGL's flush callback
  // --------------------------------------------------------------------
  void draw_pixel_at(int x, int y, Color color) override {
    if (!this->initialized_) return;
    // M5GFX converts the RGB value to grayscale for the ED047TC1 internally.
    M5.Display.drawPixel(x, y, M5.Display.color565(color.r, color.g, color.b));
  }

  // Bulk path: LVGL calls this with a rectangular tile of RGB565 pixels.
  void draw_pixels_at(int x_start, int y_start, int w, int h, const uint8_t *data,
                      display::ColorOrder order, display::ColorBitness bitness,
                      bool big_endian, int x_offset, int y_offset, int x_pad) override {
    if (!this->initialized_ || w <= 0 || h <= 0) return;

    if (bitness == display::ColorBitness::COLOR_BITNESS_565 && x_pad == 0 && x_offset == 0 && y_offset == 0) {
      // Fast path: hand the RGB565 buffer directly to M5GFX.
      // M5GFX converts each pixel to the appropriate grayscale level for
      // the ED047TC1's 4-bit greyscale pipeline.
      M5.Display.startWrite();
      M5.Display.setAddrWindow(x_start, y_start, w, h);
      // M5GFX writePixels expects little-endian 565; LVGL sends big-endian
      // when big_endian==true, so swap bytes accordingly.
      M5.Display.writePixels(reinterpret_cast<const lgfx::rgb565_t *>(data), w * h, big_endian);
      M5.Display.endWrite();
    } else {
      // Fallback: let the base class iterate pixel-by-pixel.
      display::Display::draw_pixels_at(x_start, y_start, w, h, data, order, bitness,
                                        big_endian, x_offset, y_offset, x_pad);
    }

    this->update_count_++;
    if (this->full_update_every_ > 0 && this->update_count_ % this->full_update_every_ == 0) {
      // Periodically force a full clear-and-redraw to eliminate ghosting.
      M5.Display.clearDisplay(TFT_WHITE);
    }
  }

  // --------------------------------------------------------------------
  // Configuration
  // --------------------------------------------------------------------
  void set_full_update_every(uint32_t n) { this->full_update_every_ = n; }

 protected:
  bool initialized_{false};
  uint32_t full_update_every_{30};
  uint32_t update_count_{0};
};

}  // namespace m5papers3
}  // namespace esphome

#endif  // USE_ARDUINO
