# Songs in slow motion

**Status: fixed (`src/startup.cpp`), measured at the console's speed.**

**Symptom.** A song's music and its notes moved in slow motion: the song's clock advanced 0.15 s each second
(read from the game's memory; the sound itself continuous, not starved).

**Cause.** The Beatles: Rock Band plays its songs and its menu music (the version 16 audio files) through a secure
audio path of its own, new in this game (Rock Band 2 plays its songs through XAudio2 voices). Its mixer is a thread
that wakes every millisecond, reads how far the console's audio driver has played a ring of two 256-sample blocks,
and mixes the next block when the position has moved to the other one. The console's driver takes one block every
5.3 ms. Here the sound device takes them in bursts, two at once and then none for about 10 ms, so the position comes
back to the same block and the mixer misses most of them: the song advanced only as far as it was mixed. The Guitar
Hero recompilations met the same with FMOD's mixer.

**Fix.** `audio_callback_min_interval_us = 3000`: the runtime starts the game's audio callback at least 3 ms after
the last one, so each block is seen. Measured in a song: 10.0 s of song for 10.0 s of wall time (was 1.5).

What moves with the song moved slowly with it too: the venue's and the dreamscapes' animations follow the song's
beats. The Bink videos keep their own time: the title's background video (the intro cinematic) played at 30.0 frames
a second, its rate, with and without the fix (`tools/binkrate.py`).

**Turning it off.** `audio_callback_min_interval_us = 0` in `tbrb.toml` (the songs then play in slow motion).
