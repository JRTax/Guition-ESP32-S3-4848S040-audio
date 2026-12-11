#include "ns4168_speaker.h"

namespace esphome::ns4168_speaker {

bool Ns4168Speaker::settings(tessera::SettingsPage &page) {
  page.icon = "\U000F057E";  // volume-high
  page.number(text("volume"), 0, 100, 5, "%",
              [this]() -> int { return volume_ == nullptr ? 0 : static_cast<int>(volume_->state + 0.5f); },
              [this](int value) {
                if (volume_ != nullptr) volume_->make_call().set_value(value).perform();
              });
  page.action(text("test"), "\U000F057E", [this] { sounds_.play(test_); }, nullptr);
  return true;
}

}  // namespace esphome::ns4168_speaker
