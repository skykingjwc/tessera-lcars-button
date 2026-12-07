#include "lcars_button.h"

#include <algorithm>
#include <string>

namespace esphome::lcars_button {

namespace ui = tessera::ui;

class ButtonTile : public tessera::Tile {
 public:
  ButtonTile(const tessera::Plugin *plugin, const lv_font_t *label_font)
      : plugin_(plugin), label_font_(label_font) {}

  void create(const tessera::TileContext &context) override {
    entity_ = context.entity;

    const int height = std::min(context.height, ui::mm(14));
    pill_ = ui::block(context.parent, theme::BAUHAUS_RED);
    lv_obj_set_size(pill_, context.width, height);
    lv_obj_align(pill_, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_radius(pill_, height / 2, 0);

    label_ = ui::label(pill_, tessera::Font::HEADLINE, theme::ON_ACCENT);
    if (label_font_) {
      lv_obj_set_style_text_font(label_, label_font_, LV_PART_MAIN);
    }
    const int inset = height / 2;
    lv_obj_set_width(label_, std::max(1, context.width - 2 * inset));
    lv_obj_set_style_text_align(label_, LV_TEXT_ALIGN_RIGHT, 0);
    lv_obj_align(label_, LV_ALIGN_CENTER, 0, 0);
    ui::set_text(label_, *context.name ? context.name : plugin_->text("button"));
  }

  void on_theme() override {
    lv_obj_set_style_bg_color(pill_, ui::color(theme::BAUHAUS_RED), 0);
    ui::set_color(label_, theme::ON_ACCENT);
  }

  void on_tap() override {
    if (entity_.compare(0, 7, "script.") == 0) {
      tessera::action("script.turn_on", entity_);
    }
  }

 private:
  const tessera::Plugin *plugin_;
  const lv_font_t *label_font_;
  std::string entity_;
  lv_obj_t *pill_{};
  lv_obj_t *label_{};
};

void LcarsButton::setup() {
  add_tile("button", [this]() { return new ButtonTile(this, label_font_); });
}

}  // namespace esphome::lcars_button
