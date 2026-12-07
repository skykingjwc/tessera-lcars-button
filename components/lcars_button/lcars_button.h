#pragma once

#include "esphome/components/smart_display/plugin_api.h"
#include "esphome/core/component.h"

namespace esphome::lcars_button {

class LcarsButton : public Component, public tessera::Plugin {
 public:
  void set_label_font(const lv_font_t *font) { label_font_ = font; }
  void setup() override;
  float get_setup_priority() const override { return setup_priority::DATA; }

 private:
  const lv_font_t *label_font_{nullptr};
};

}  // namespace esphome::lcars_button
