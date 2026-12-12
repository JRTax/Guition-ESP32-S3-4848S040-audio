# Changelog

## 0.3.0 - 2026-12-11
- New: sounds of your own. Every WAV file in the plugin's `sounds` folder is built into the screen under its file name; any 16-bit WAV works, mono or stereo, at any rate.
- New: the **Sound button** tile. Place it in Layout, type the name of a sound in the inspector, and a tap plays it, without Home Assistant.
- New: play a sound from a Home Assistant automation. The screen has a text **Play sound** (`text.set_value` with the sound's name), a button **Stop sound** and a **Sound status** sensor.
- New: on the screen's settings page, choose a sound and play it, next to the volume.
- The old **Test sound** row is now the sound called `test`; the file stays and can be deleted.

## 0.2.0 - 2026-12-11
- New: **Speaker volume**, from 0 to 100 % in steps of 5, on the speaker's settings page, in the plugin's details on the screen's Plugins tab and as an entity in Home Assistant. It starts at 70 % and is kept over a restart; every sound on the speaker follows it.

## 0.1.0 - 2026-12-11
- First version: the NS4168 speaker of the Guition 4-inch screen as the screen's speaker, with a **Test sound** row on the screen's settings page.
