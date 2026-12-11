#include "ns4168_speaker.h"

namespace esphome::ns4168_speaker {

bool Ns4168Speaker::settings(tessera::SettingsPage &page) {
  page.icon = "\U000F057E";  // volume-high
  page.action(text("test"), "\U000F057E", [this] { sounds_.play(test_); }, nullptr);
  return true;
}

}  // namespace esphome::ns4168_speaker
