#include "ns4168_speaker.h"

#include <cctype>

namespace esphome::ns4168_speaker {

using tessera::Font;
using tessera::Tone;
namespace ui = tessera::ui;

static constexpr uint32_t ICON_VOLUME_HIGH = 0xF057E;

std::string Ns4168Speaker::normalize(const std::string &text) {
  std::string out;
  bool gap = false;
  for (unsigned char c : text) {
    if (std::isalnum(c)) {
      if (gap && !out.empty()) out += '_';
      out += static_cast<char>(std::tolower(c));
      gap = false;
    } else {
      gap = true;
    }
  }
  return out;
}

void Ns4168Speaker::say(const std::string &text) {
  if (status_ != nullptr) status_->publish_state(text);
}

bool Ns4168Speaker::play(const std::string &name) {
  const std::string key = normalize(name);
  for (const Entry &entry : list_) {
    if (entry.name != key) continue;
    sounds_.play(entry.sound);
    say("playing: " + entry.name);
    return true;
  }
  say("unknown sound: " + (key.empty() ? std::string("(no name)") : key));
  return false;
}

void Ns4168Speaker::stop() { sounds_.stop(); }

void Ns4168Speaker::loop() {
  sounds_.loop();
  const bool now = sounds_.playing();
  if (was_playing_ && !now) say("idle");
  was_playing_ = now;
}

bool Ns4168Speaker::settings(tessera::SettingsPage &page) {
  page.icon = "\U000F057E";  // volume-high
  page.number(text("volume"), 0, 100, 5, "%",
              [this]() -> int { return volume_ == nullptr ? 0 : static_cast<int>(volume_->state + 0.5f); },
              [this](int value) {
                if (volume_ != nullptr) volume_->make_call().set_value(value).perform();
              });
  if (list_.empty()) return true;
  std::vector<std::string> names;
  for (int i = 0; i < static_cast<int>(list_.size()); i++) {
    names.push_back(list_[i].name);
    if (list_[i].name == "test") selected_ = i;
  }
  page.choice(text("sound"), names, [this]() -> int { return selected_; }, [this](int index) { selected_ = index; });
  page.action(text("play"), "\U000F057E",
              [this] {
                if (sounds_.playing()) {
                  stop();
                } else if (selected_ >= 0 && selected_ < static_cast<int>(list_.size())) {
                  play(list_[selected_].name);
                }
              },
              nullptr, [this]() -> std::string { return sounds_.playing() ? text("playing") : ""; })
      .active([this] { return sounds_.playing(); });
  return true;
}

// The Sound button: a key with the speaker's icon and the tile's name (or the sound's), which plays the sound named in
// its option when it is tapped. The icon lights while the sound plays, or turns red when there is no such sound.
class SoundTile : public tessera::Tile {
 public:
  explicit SoundTile(Ns4168Speaker *plugin) : plugin_(plugin) {}

  void create(const tessera::TileContext &c) override {
    width_ = c.width;
    height_ = c.height;
    const char *sound = c.options["sound"] | "";
    sound_ = sound;
    std::string words = c.name;
    if (words.empty()) words = sound_;
    if (words.empty()) words = plugin_->text("choose_sound");

    const int gap = ui::px(4);
    const Font glyph = ui::line_height(Font::ICON) + gap + ui::line_height(Font::BODY) <= height_ ? Font::ICON : Font::ICON_SMALL;
    icon_ = ui::label(c.parent, glyph, theme::INK);
    lv_obj_set_width(icon_, width_);
    lv_obj_set_style_text_align(icon_, LV_TEXT_ALIGN_CENTER, 0);
    ui::set_text(icon_, ui::icon(ICON_VOLUME_HIGH));
    title_ = ui::label(c.parent, Font::BODY, theme::MUTED);
    lv_obj_set_width(title_, width_);
    lv_obj_set_style_text_align(title_, LV_TEXT_ALIGN_CENTER, 0);
    ui::set_text(title_, words);

    // The icon and the words under it, together in the middle of the card.
    const int ih = ui::line_height(glyph), th = ui::line_height(Font::BODY);
    const int top = (height_ - ih - gap - th) / 2;
    lv_obj_set_pos(icon_, 0, top > 0 ? top : 0);
    lv_obj_set_height(icon_, ih);
    lv_obj_set_pos(title_, 0, (top > 0 ? top : 0) + ih + gap);
    lv_obj_set_height(title_, th);
  }

  void on_tick(uint32_t epoch) override {
    if (lit_ && !plugin_->playing()) {
      lit_ = false;
      ui::set_tone(icon_, Tone::NORMAL, theme::INK);
    }
  }

  void on_theme() override {
    ui::set_color(icon_, theme::INK);
    ui::set_color(title_, theme::MUTED);
  }

  void on_tap() override {
    const bool found = !sound_.empty() && plugin_->play(sound_);
    ui::set_tone(icon_, found ? Tone::ACCENT : Tone::ALERT, theme::INK);
    lit_ = true;
  }

 private:
  Ns4168Speaker *plugin_;
  int width_ = 0, height_ = 0;
  std::string sound_;
  bool lit_ = false;
  lv_obj_t *icon_{}, *title_{};
};

void Ns4168Speaker::setup() {
  // The id is the tile's id in the manifest; the core makes a SoundTile for every card that shows one.
  add_tile("sound_button", [this]() { return new SoundTile(this); });
  say("idle");
}

}  // namespace esphome::ns4168_speaker
