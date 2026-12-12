#pragma once

#include <deque>
#include <vector>
#include <string>

#include "esphome/core/component.h"
#include "esphome/components/number/number.h"
#include "esphome/components/speaker/speaker.h"
#include "esphome/components/text_sensor/text_sensor.h"
#include "esphome/components/smart_display/plugin_api.h"
#include "esphome/components/smart_display/plugin_sound.h"

namespace esphome::ns4168_speaker {

// The plugin: the sounds of sounds/ (built in by __init__.py) played on the speaker (ts_speaker), by name. A name comes
// from a Sound button tile, from Home Assistant (the text "Play sound" of plugin.yaml) or from the screen's settings
// page, which also has the speaker's volume. The speaker itself is the i2s_audio speaker of plugin.yaml, and so is the
// volume: a template number that sets the speaker's volume when it changes.
class Ns4168Speaker : public Component, public tessera::Plugin {
 public:
  float get_setup_priority() const override { return setup_priority::DATA; }
  void setup() override;
  void loop() override;
  bool settings(tessera::SettingsPage &page) override;
  void before_update() override { sounds_.stop(); }

  void set_speaker(speaker::Speaker *s) { sounds_.set_speaker(s); }
  void set_volume(number::Number *n) { volume_ = n; }
  void set_status(text_sensor::TextSensor *s) { status_ = s; }
  void add_sound(const std::string &name, tessera::Sound sound) { list_.push_back({name, sound}); }

  // Play the sound called `name` (any spelling __init__.py's sound_name() would give the same name). False, and
  // "unknown sound" in the status, when there is none.
  bool play(const std::string &name);
  void stop();
  bool playing() const { return sounds_.playing(); }

  // Lowercase letters and digits, runs of anything else one `_`: the name of a sound (the same as __init__.py's).
  static std::string normalize(const std::string &text);

 protected:
  struct Entry {
    std::string name;
    tessera::Sound sound;
  };
  void say(const std::string &text);

  std::deque<Entry> list_;  // a deque: the player keeps the address of the sound that plays
  number::Number *volume_{};
  text_sensor::TextSensor *status_{};
  tessera::SoundPlayer sounds_;
  bool was_playing_{false};
  int selected_{0};  // the sound the settings page plays
};

}  // namespace esphome::ns4168_speaker
