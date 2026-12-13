#include "ns4168_speaker.h"

#include <cctype>

namespace esphome::ns4168_speaker {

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

void Ns4168Speaker::setup() { say("idle"); }

}  // namespace esphome::ns4168_speaker
