Put your own sounds here: every .wav file in this folder is built into the screen, under its file name.

  doorbell.wav  ->  the sound "doorbell"
  Dog Bark.wav  ->  the sound "dog_bark"  (lowercase, anything but letters and digits becomes _)

Any WAV file of 16-bit samples, mono or stereo, at any rate. It is made mono at 48 kHz when the screen is built.
A sound may last 8 seconds, and all of them together 16 seconds (a second takes 96 KB of flash).
Not a WAV file yet? ffmpeg -i bell.mp3 -ac 1 -ar 48000 -c:a pcm_s16le bell.wav

Then build the screen again: open the plugin on the screen's Plugins tab and press Build again.
test.wav is the sound of the Test row on the screen's settings page. Delete it if you do not want it.
