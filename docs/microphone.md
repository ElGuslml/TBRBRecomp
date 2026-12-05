# The microphone

**Status: the crash fixed in the runtime (SDK branch `fix/usb-mic-apcs`, for release 0.1.0); the singer heard and
scored, checked with a tone through a virtual audio cable at 60 and 160 FPS. The pitch's precision and the voice
monitor's switch are Rock Band 2's (RB2Recomp), ported: not yet sung through by a player here.**

## The game closed at its start with a microphone

**Symptom.** With a microphone chosen in the launcher, the game closed a few seconds after starting, as soon as it
began to read the microphone. Without one it ran.

**Cause.** Two faults in the runtime's kernel, both met by the XDK's USB microphone library. For each read the game
gives it a completion routine; the library queues it to the reading thread as an APC, holding a reference on that thread
for it.
- `ObReferenceObject` did nothing, while the APC's `ObDereferenceObject` released a reference: the reading thread lost
  its last reference after a few reads and its memory was freed under it.
- After an APC's own routine had freed it (as the console leaves to that routine), the runtime freed it a second time.
  By then the game had made the next read's APC at the same address, so that one was freed while in use; the thread's
  list of APCs then held the same APC twice and broke.

**Fix.** In the runtime (SDK `xboxkrnl_ob.cpp`, `xthread.cpp`): `ObReferenceObject` takes a reference, released by
`ObDereferenceObject`; an APC whose routine is the game's is freed by the game alone. Checked: the game reads the
microphone 500 times a second (2 ms each: all of it) and plays songs with it. With either fault left in, it still closes.

**How to turn it off.** Not a setting: without a microphone (the launcher's Microphone empty) the code is not reached.

## How precisely the pitch is read

**Symptom (in Rock Band 2).** The pitch arrow less steady than it should be, and a vibrato never rewarded above 60 FPS.

**Causes.** The game's pitch detector has a low-pass made for a lower rate: what a PC microphone records between 3 and
10 kHz folds into the band it analyses. Above 60 FPS, the voice's energy and the pitch arrow are smoothed by a fixed
part a frame (2.7 times faster at 160 FPS), and the vibrato is told by the frames between the pitch's turns (never
accepted at 160 FPS).

**Fix.** `src/vocals.cpp`: the detector reads a copy of the samples low-passed at 2.7 kHz (the game's own samples are put
back after it); the energy's and the arrow's smoothing have the same strength in time at any frame rate; the vibrato
counter runs 60 times a second. Measured in Rock Band 2: a held note's deviation from 0.13 to 0.01-0.05 semitones, and a
vibrato accepted at 160 FPS as at 60. Here: a held tone scores at 160 FPS with the arrow on the note.

**How to turn it off.** `tbrb_mic_prefilter = false` (in `tbrb.toml`); the smoothing and the vibrato are the game's at
60 FPS.

## Feedback through speakers

**Symptom.** Singing with speakers, the microphone whistles (feedback).

**Cause.** As on the console, the game plays the singer's voice back through its sound. A PC microphone near speakers
hears its own voice back and the loop builds up.

**Fix.** `tbrb_mic_monitor` (on by default, as on the console; the launcher's Mods > Sound "Your voice in the
speakers"): off, the game's playback voice gets volume 0 when it is made and at every poll, through the game's own mute
(`src/vocals.cpp`). The voice still runs, silent; singing and scoring are unchanged (checked at 160 FPS). With the
monitor on, a lower microphone Gain (the launcher's Controls) also helps.

**Not needed here.** Rock Band 2's other microphone fix (its library cleared each read's event by writing to it, and
the runtime keeps an event's state elsewhere): this game's library reads through completion routines, not events.
