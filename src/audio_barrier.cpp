// tbrb - the audio mixer's barrier between its threads, without its race (docs/audio-mixer-barrier.md).
//
// The game's audio library (XAudio2, linked into the executable; the same code as Rock Band 2's instruction for
// instruction) mixes on two threads, one processor each (Rock Band 2's on processors 4 and 5): the master
// (sub_82648100), woken for each block of audio, and a second one (sub_826481C8) the master wakes through a semaphore
// (0x82AEBD88). Both are created by sub_82648498. In a pass (sub_82647A80) both run the mixing graph's stages
// (sub_826478C8), 1 + the count at +128 of the engine (the object at [0x82AEBDBC]), and after each stage they meet at a
// barrier, sub_82646F68:
//   - eight bytes of the engine, one for each processor: +356 for the first stage's, then +364 and +356 in turn;
//   - a thread sets its processor's byte, then reads the eight until they are the mask of every mixing thread (the
//     words at +308, one for each processor): it clears them and goes on; or until they are all zero (the other
//     thread cleared them): it goes on.
// So the thread that waits has to see the bytes while they are zero. With an even count of stages after the first,
// the last barrier of a pass and the first of the next are the same eight bytes. On the console the second thread has
// its processor to itself and reads them every few cycles. Here Windows can take the processor from it while it
// waits at the last barrier: the master clears the bytes, ends the pass, starts the next and sets its byte again
// before the second thread runs. That one then sees neither the mask nor zero, and the master waits for its byte:
// both spin for good (two processors at 100 %), nothing is mixed any more, and a song, whose time is the audio's,
// stops where it is. Seen in Rock Band 2 (its sub_8269B4F0, RB2Recomp's docs/audio-mixer-barrier.md), at the end of a
// song and 43 s into a run in the menus; not seen here yet.
//
// The hook keeps the barrier and counts its rounds: a thread that arrives last ends the round, and one that waits
// leaves when the round it arrived in has ended, however late it looks. The guest's bytes are not used.

#include "settings.h"

#include <rex/kernel/object/kernel_thread.h>
#include <rex/ppc/hook.h>
#include <rex/ppc/context.h>

#include <immintrin.h>

#include <array>
#include <atomic>
#include <cstdint>
#include <cstring>
#include <mutex>


namespace {

constexpr uint32_t kProcessorOfThread = 268;  // In a thread's PCR (r13): the processor it runs on.
constexpr uint32_t kEngineThreads = 304;      // How many threads mix; 0: no barrier.
constexpr uint32_t kEngineThreadOn = 308;     // Six words, one for each processor: its mixing thread, or 0.
constexpr uint32_t kProcessors = 6;

struct Barrier {
  uint32_t address = 0;            // The guest's eight bytes this one stands for (under `mutex`).
  uint32_t arrived = 0;            // The processors whose threads wait in this round (under `mutex`).
  std::atomic<uint32_t> round{0};  // Rounds ended.
};

std::mutex mutex;
std::array<Barrier, 8> barriers;  // The game has two.

uint32_t LoadWord(const uint8_t* base, uint32_t address) {
  uint32_t value;
  std::memcpy(&value, base + address, sizeof(value));
  return _byteswap_ulong(value);
}

}  // namespace

REX_EXTERN(__imp__sub_82646F68);

// The mixer's barrier: r3 the engine, r4 the barrier's eight bytes.
REX_HOOK_RAW(sub_82646F68) {
  const uint32_t engine = ctx.r3.u32;
  if (!tbrb::GetSettings().audio_barrier_rounds.Get() || LoadWord(base, engine + kEngineThreads) == 0) {
    __imp__sub_82646F68(ctx, base);
    return;
  }
  uint32_t everyone = 0;
  for (uint32_t i = 0; i < kProcessors; ++i) {
    if (LoadWord(base, engine + kEngineThreadOn + 4 * i) != 0) everyone |= 1u << i;
  }
  const uint32_t processor = base[ctx.r13.u32 + kProcessorOfThread];

  Barrier* barrier = nullptr;
  uint32_t round = 0;
  {
    std::lock_guard<std::mutex> lock(mutex);
    for (Barrier& candidate : barriers) {
      if (candidate.address == ctx.r4.u32 || candidate.address == 0) {
        candidate.address = ctx.r4.u32;
        barrier = &candidate;
        break;
      }
    }
    if (barrier) {
      barrier->arrived |= 1u << (processor & 31);
      if ((barrier->arrived & everyone) == everyone) {
        // The last to arrive: the round ends, and those waiting in it go on.
        barrier->arrived = 0;
        barrier->round.fetch_add(1, std::memory_order_release);
        return;
      }
      round = barrier->round.load(std::memory_order_relaxed);
    }
  }
  if (!barrier) {
    __imp__sub_82646F68(ctx, base);  // More barriers than the game has: its own code.
    return;
  }
  // A stage is short and these are the audio's threads: the wait spins, as the game's. When the title ends the SDK
  // stops the other mixing thread first, and this one, spinning in host code, cannot be stopped from outside (the
  // SDK redirects only a thread in recompiled code): it asks itself, and leaves as the SDK stops a guest thread.
  for (uint32_t spins = 1; barrier->round.load(std::memory_order_acquire) == round; ++spins) {
    _mm_pause();
    if ((spins & 255) == 0 && rex::kernel::KernelThread::IsStopPending()) {
      rex::kernel::KernelThread::CheckStop();
    }
  }
}
