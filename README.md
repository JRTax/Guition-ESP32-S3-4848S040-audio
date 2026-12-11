# NS4168 speaker

The Guition 4-inch screen (ESP32-S3-4848S040) has a speaker connector with an NS4168 amplifier behind it. This plugin
makes that speaker work as the screen's speaker, so other plugins that need one, such as **Tap sound**, can use it.

## What you need

- A Guition 4-inch screen (ESP32-S3-4848S040) with a small speaker on its speaker connector.
- A screen **without** relays. On the "Y" bases with relays the same three pins drive the relays instead of the
  amplifier, so this plugin and **Guition relays** never go on one screen.
- For the speaker to work, you need to move the resistors from R25, R26 and R27 to R21, R22, R23.

## Set up

1. In Tessera, open **Plugins**, choose **NS4168 speaker** and tick your screen.
2. Add it. The screen builds once.
3. On the screen, hold the top bar, then **Settings**, **Plugins**, **Speaker**, and tap **Test sound**. Two short
   notes should play.
4. Not the right loudness? Change **Volume** on the same page, or **Speaker volume** in the plugin's details on the
   screen's Plugins tab, and tap **Test sound** again.
5. Now add a plugin that needs a speaker, such as **Tap sound**.

## Good to know

- The pins are the speaker connector's: DOUT GPIO40, BCLK GPIO1 and LRCLK GPIO2, without a master clock.
- The NS4168 is a mono amplifier, so the speaker plays mono at 48 kHz, like the speaker of every other Tessera screen.
- **Speaker volume** (0 to 100 %, in steps of 5) is an entity of the screen in Home Assistant too. It starts at 70 % and
  is kept over a restart. Every sound on the speaker follows it, and it is a software volume: the NS4168 has no volume
  control of its own.
- A plugin that must be louder than the screen, such as an alarm clock, cannot lift this volume: only a board's own
  speaker offers that.
- No sound? Check that the speaker is on the connector, and that the screen is not on a base with relays.
- This plugin has not been tried on every batch of this board yet. If yours sounds wrong or stays silent, please say so
  in an issue.
