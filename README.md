# Be aware this is still in testing phase!

# NS4168 speaker

The Guition 4-inch screen (ESP32-S3-4848S040) has a speaker connector with an NS4168 amplifier behind it. This plugin
makes that speaker work as the screen's speaker, so other plugins that need one, such as **Tap sound**, can use it.

## What you need

- A Guition 4-inch screen (ESP32-S3-4848S040) with a small speaker on its speaker connector.
- A screen **without** relays. On the "Y" bases with relays the same three pins drive the relays instead of the
  amplifier, so this plugin and **Guition relays** never go on one screen.

## Set up

1. In Tessera, open **Plugins**, choose **NS4168 speaker** and tick your screen.
2. Add it. The screen builds once.
3. On the screen, hold the top bar, then **Settings**, **Plugins**, **Speaker**, and tap **Test sound**. Two short
   notes should play.
4. Now add a plugin that needs a speaker, such as **Tap sound**.

## Good to know

- The pins are the speaker connector's: DOUT GPIO40, BCLK GPIO1 and LRCLK GPIO2, without a master clock.
- The NS4168 is a mono amplifier, so the speaker plays mono at 48 kHz, like the speaker of every other Tessera screen.
- The volume is the screen's own volume.
- No sound? Check that the speaker is on the connector, and that the screen is not on a base with relays.
- This plugin has not been tried on every batch of this board yet. If yours sounds wrong or stays silent, please say so
  in an issue.
