// tbrb - the game's waits for the GPU without spinning (docs/cpu-gpu-waits.md).
//
// The XDK's D3D library (2.0.8276, Guitar Hero 5's instruction for instruction) waits for the GPU in six loops
// (sub_82677488 in the present, sub_8267A3F8 on a fence, sub_82679CC0, sub_82679D58, sub_8267C410, sub_8267BE20):
// each fills a record on its stack (sub_826664C8: the device, the GPU's position, the start tick) and calls
// sub_826665D8 for every check while its condition is still false (a delay of 32 db16cyc, then a hang check: no
// progress for 5000 ticks is a hang). On the console that costs nothing; here a thread that waits there keeps a core
// busy. Rock Band 2 (the same six loops in XDK 2.0.7645, its sub_826BC0A0) kept its main thread at 99 % at the title,
// in the menus and in a song. The hook at sub_826665D8's entry spins briefly (a short wait is unchanged) and then
// sleeps in slices, as Rock Band 2's, Kameo's, GRAW's, POTCAWE's and the Guitar Hero games' do (Guitar Hero 5's
// GH5GpuWaitHook on the same function).

#include "settings.h"

#include <immintrin.h>

#include <algorithm>
#include <chrono>

#include <rex/kernel/object/kernel_thread.h>
#include <rex/platform/thread.h>

namespace {

using Clock = std::chrono::steady_clock;

// A check that comes more than this long after the previous one on the same thread starts a new wait: the loop
// ended and the thread did other work in between.
constexpr auto kNewWaitGap = std::chrono::milliseconds(1);

struct WaitState {
  Clock::time_point start;
  Clock::time_point last;
};

thread_local WaitState t_gpu_wait;

}  // namespace

// [[midasm_hook]] at the entry of sub_826665D8: a check of a D3D wait for the GPU whose condition is still false.
// When the title ends the GPU makes no more progress, and the thread would wait here, mostly asleep in host code, which
// the SDK cannot stop from outside (it redirects only a thread in recompiled code; the game's main thread took 2 s to
// stop): it asks itself, and leaves as the SDK stops a guest thread.
void TBRBGpuWaitHook() {
  if (rex::kernel::KernelThread::IsStopPending()) {
    rex::kernel::KernelThread::CheckStop();
  }
  const int32_t sleep_us = tbrb::GetSettings().gpu_wait_sleep_us.Get();
  if (sleep_us <= 0) {
    return;
  }
  WaitState& state = t_gpu_wait;
  const Clock::time_point now = Clock::now();
  if (now - state.last > kNewWaitGap) {
    state.start = now;
  }
  state.last = now;
  const int32_t spin_us = std::max(0, tbrb::GetSettings().gpu_wait_spin_us.Get());
  if (now - state.start < std::chrono::microseconds(spin_us)) {
    _mm_pause();
    return;
  }
  // On the timer alone: SleepFor would spin its last 250 us, a core's worth of CPU over a wait in slices.
  rex::platform::SleepOnTimer(std::chrono::microseconds(sleep_us));
  state.last = Clock::now();
}
