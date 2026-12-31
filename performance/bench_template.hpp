#pragma once
#include <algorithm>
#include <chrono>
#include <vector>

// Prevents the compiler from optimizing away a computed value under -O3
template <typename T> inline void do_not_optimize(T const &value) {
  asm volatile("" : : "r,m"(value) : "memory");
}

template <typename Fn>
double bench_ms(Fn &&fn, int warmup = 3, int iters = 15) {
  for (int i = 0; i < warmup; ++i) {
    fn();
  }

  std::vector<double> samples_ms;
  samples_ms.reserve(iters);

  for (int i = 0; i < iters; ++i) {
    auto t0 = std::chrono::steady_clock::now();
    fn();
    auto t1 = std::chrono::steady_clock::now();
    samples_ms.push_back(
        std::chrono::duration<double, std::milli>(t1 - t0).count());
  }

  // Median is much less sensitive to OS scheduling spikes than the mean
  std::sort(samples_ms.begin(), samples_ms.end());
  return samples_ms[samples_ms.size() / 2];
}
