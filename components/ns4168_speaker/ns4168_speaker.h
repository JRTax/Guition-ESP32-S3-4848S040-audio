#pragma once

#include "esphome/core/component.h"
#include "esphome/components/speaker/speaker.h"
#include "esphome/components/smart_display/plugin_api.h"
#include "esphome/components/smart_display/plugin_sound.h"

namespace esphome::ns4168_speaker {

// The plugin: a row on the screen's settings page that plays a short test sound on the speaker (ts_speaker), so the
// NS4168 can be tried without any other plugin. The speaker itself is the i2s_audio speaker of plugin.yaml.
class Ns4168Speaker : public Component, public tessera::Plugin {
 public:
  float get_setup_priority() const override { return setup_priority::LATE; }
  void loop() override { sounds_.loop(); }
  bool settings(tessera::SettingsPage &page) override;
  void before_update() override { sounds_.stop(); }

  void set_speaker(speaker::Speaker *s) { sounds_.set_speaker(s); }
  void set_test(tessera::Sound s) { test_ = s; }

 protected:
  tessera::Sound test_;
  tessera::SoundPlayer sounds_;
};

}  // namespace esphome::ns4168_speaker
