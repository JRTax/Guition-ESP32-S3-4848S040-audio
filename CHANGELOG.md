# Changelog

## 0.4.0 - 2026-12-12
- Removed the **Sound button** tile: sounds play from Home Assistant (the text **Play sound**) and from the screen's settings page.
- Seven sounds come with the plugin: `correct_answer`, `doorbell`, `easter_egg_tada`, `error_cloud_expired`, `interface_back`, `jack_connected` and `ton`, next to `test`.
- A sound may last 10 seconds, and all of them 30 seconds together (it was 8 and 16).

## 0.3.0 - 2026-12-11
- New: sounds of your own. Every WAV file in the plugin's `sounds` folder is built into the screen under its file name; any 16-bit WAV works, mono or stereo, at any rate.
- New: the **Sound button** tile (removed again in 0.4.0).
- New: play a sound from a Home Assistant automation. The screen has a text **Play sound** (`text.set_value` with the sound's name), a button **Stop sound** and a **Sound status** sensor.
- New: on the screen's settings page, choose a sound and play it, next to the volume.
- The old **Test sound** row is now the sound called `test`; the file stays and can be deleted.

## 0.2.0 - 2026-12-11
- New: **Speaker volume**, from 0 to 100 % in steps of 5, on the speaker's settings page, in the plugin's details on the screen's Plugins tab and as an entity in Home Assistant. It starts at 70 % and is kept over a restart; every sound on the speaker follows it.

## 0.1.0 - 2026-12-11
- First version: the NS4168 speaker of the Guition 4-inch screen as the screen's speaker, with a **Test sound** row on the screen's settings page.
