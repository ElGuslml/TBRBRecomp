# The audio stops and two processors stay at 100 %

**Symptom.** Seen in Rock Band 2, whose audio library is the same code (not seen in this game yet): at some point (40
seconds after the start, or at the end of a song) two of the game's threads go to 100 % of a processor each and stay
there. The sound stops. The menus go on working; a song stops where it is and never ends (its time is the audio's).

**Cause.** A race in the game's audio library (XAudio2, linked into the executable), which the console's scheduling
never loses. The library mixes on two threads, one processor each (`sub_82648100`, the master, and `sub_826481C8`).
In a pass (`sub_82647A80`) both run the mixing graph's stages and meet after each one at a barrier (`sub_82646F68`):
eight bytes of the engine (the object at `[0x82AEBDBC]`), one for each processor. A thread sets its byte and reads the
eight until they are every mixing thread's (it clears them and goes on) or all zero (the other cleared them). There
are two such barriers (`+356` and `+364`), used in turn, and with an even count of stages after the first (20 in
Rock Band 2's menus) the last barrier of a pass is also the first of the next.

So the second thread, waiting at a pass's last barrier, has to see the bytes while they are zero: after the master
cleared them and before it sets its own again in the next pass. On the console it has its processor to itself and
reads them every few cycles. On Windows the processor can be taken from it for longer than that: it comes back to
the master's byte alone, which is neither every thread's nor zero, and the master waits for its byte. Both spin for
good.

**Fix.** `src/audio_barrier.cpp` replaces the barrier (`REX_HOOK_RAW(sub_82646F68)`) with one that counts its rounds:
the thread that arrives last ends the round, and a thread that waits leaves when the round it arrived in has ended,
however late it looks. The wait still spins, as the game's: a stage is short. The barrier, its pass and both threads
are Rock Band 2's (`sub_8269B4F0`, `sub_8269C008`, `sub_8269C710`, `sub_8269C7D8`) instruction for instruction, the
engine's offsets the same.

**Checked** in Rock Band 2 with a temporary probe that slept 12 ms in one wait of 97: with the game's own algorithm
both threads were stuck within seconds; with the rounds, 4,700 such delays in a row, no thread stuck. Not run yet here.

**Closing the game** (on the ReXGlue SDK 0.13, 2026-12-07): when the title ends the SDK stops the other mixing thread
first, and a thread waiting at the barrier waited for it for good: the window did not answer (Alt+F4 in a song). The
wait now asks whether its thread must stop, and stops as the SDK stops a guest thread.

**Turning it off.** `tbrb_audio_barrier_rounds = false` in `tbrb.toml` (the game's own barrier).
