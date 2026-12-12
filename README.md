# NS4168 speaker

The Guition 4-inch screen (ESP32-S3-4848S040) has a speaker connector with an NS4168 amplifier behind it. This plugin
makes that speaker work as the screen's speaker, so other plugins that need one, such as **Tap sound**, can use it. It
also plays sounds of your own: from a button on the screen, from a Home Assistant automation, or from the settings page.

## What you need

- A Guition 4-inch screen (ESP32-S3-4848S040) with a small speaker on its speaker connector.
- A screen **without** relays. On the "Y" bases with relays the same three pins drive the relays instead of the
  amplifier, so this plugin and **Guition relays** never go on one screen.

## Set up

1. In Tessera, open **Plugins**, choose **NS4168 speaker** and tick your screen.
2. Add it. The screen builds once.
3. On the screen, hold the top bar, then **Settings**, **Plugins**, **Speaker**. Tap **Play sound**: the sound `test`
   (two short notes) plays.
4. Not the right loudness? Change **Volume** on the same page, or **Speaker volume** in the plugin's details on the
   screen's Plugins tab, and play it again.
5. Now add a plugin that needs a speaker, such as **Tap sound**, or add sounds of your own (below).

## Your own sounds

1. Put a WAV file in the plugin's `components/ns4168_speaker/sounds/` folder. The file's name is the sound's name:
   `doorbell.wav` is the sound `doorbell`, and `Dog Bark.wav` is `dog_bark` (lowercase; anything but letters and
   digits becomes `_`). If you added the plugin from a folder, that is
   `/config/tessera-plugins/ns4168_speaker/components/ns4168_speaker/sounds/`; from GitHub, commit the file to your
   repository.
2. Any WAV file of 16-bit samples works, mono or stereo, at any rate: the build makes it mono at 48 kHz, the speaker's
   rate. Not a WAV file yet (an MP3, say)? One command does it:
   `ffmpeg -i bell.mp3 -ac 1 -ar 48000 -c:a pcm_s16le bell.wav`
3. Build the screen again: open the plugin on the screen's Plugins tab and press **Build again** (from GitHub, tap the
   update once you pushed).

A sound may last 8 seconds, and all of them together 16 seconds: a second of sound takes 96 KB of the screen's flash,
and the build tells you when it is too much. `test.wav` is there to try the speaker; delete it if you like.

## Play a sound

- **From a button in Tessera.** In Layout, place the **Sound button** tile from the library's Plugins group, and type
  the sound's name in the inspector (`doorbell`). A tap plays it, on the screen alone, without Home Assistant. The
  tile shows the name you gave the tile, or the sound's. Its icon lights while the sound plays, and turns red when
  there is no sound of that name.
- **From a Home Assistant automation.** The screen's device has a text **Play sound**. Write a sound's name in it and
  the sound plays, every time, even when it is the name written before:

  ```yaml
  action: text.set_value
  target:
    entity_id: text.kitchen_screen_play_sound   # yours is text.<your screen>_play_sound
  data:
    value: doorbell
  ```

  **Stop sound** is a button (`button.press`), and the sensor **Sound status** says `idle`, `playing: doorbell` or
  `unknown sound: doorbel`, for an automation that waits for the end, or to see why nothing played.
- **From the settings page.** Hold the top bar, then **Settings**, **Plugins**, **Speaker**: choose a sound and tap
  **Play sound** (tap again to stop it).

A sound that plays is replaced by the next one: one at a time. Every sound follows **Speaker volume**.

## Good to know

- The pins are the speaker connector's: DOUT GPIO40, BCLK GPIO1 and LRCLK GPIO2, without a master clock.
- The NS4168 is a mono amplifier, so the speaker plays mono at 48 kHz, like the speaker of every other Tessera screen.
- **Speaker volume** (0 to 100 %, in steps of 5) is an entity of the screen in Home Assistant too. It starts at 70 % and
  is kept over a restart. It is a software volume: the NS4168 has no volume control of its own.
- A plugin that must be louder than the screen, such as an alarm clock, cannot lift this volume: only a board's own
  speaker offers that.
- No sound? Check that the speaker is on the connector, and that the screen is not on a base with relays.
- This plugin has not been tried on every batch of this board yet. If yours sounds wrong or stays silent, please say so
  in an issue.
