# Audio latency

**Status: Rock Band 2's settings, not measured here yet.**

## Symptom

In Rock Band 2 (the same engine, RB2Recomp) the sound came about a tenth of a second after the game made it: strums,
the menus' sounds and the song itself late against the picture and the hands, which the game's own audio calibration
had to make up.

## Measured in Rock Band 2

A song played by the autoplay, a Focusrite Scarlett on 48 kHz, from the game's frame to the driver:

| Output | Game frames queued | Latency |
|---|---|---|
| Shared (Windows' mix) | 8 (the SDK's default) | 90.9 ms |
| Shared | 4 | 70.0 ms |
| Exclusive ("Low latency audio") | 8 | about 53 ms |
| Exclusive | 2 | about 21 ms |

## The settings

`src/startup.cpp`: `audio_maxqframes = 4` (the least the SDK allows for the shared output), and for the launcher's
Settings > Game > "Low latency audio" (`audio_wasapi_exclusive`, off by default) 10 ms kept in the device and
`audio_wasapi_exclusive_queue = 2`. With the exclusive output other programs are not heard while the game holds the
device. After a change, redo the game's audio calibration (its Options).

On the ReXGlue SDK 0.13 (2026-12-07) these are `apu.max_queued_frames`, `apu.wasapi_exclusive`,
`apu.wasapi_exclusive_buffer_ms` and `apu.wasapi_exclusive_queue`, the old names kept as aliases. The exclusive output
is part of the SDK's SDL3 audio driver there, and the device falls back to the shared output when it refuses exclusive
mode. Checked through a VB-Audio cable in exclusive mode: a song without dropouts.

## Turning it off

`audio_maxqframes = 8` in tbrb.toml (the SDK's default); "Low latency audio" off in the launcher.
