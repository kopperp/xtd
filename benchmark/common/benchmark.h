/*
 * Copyright 2026 European Organization for Nuclear Research (CERN)
 * Authors: Patrick Kopper <patrick.kopper@cern.ch>
 * SPDX-License-Identifier: MPL-2.0
 */

#pragma once

// C++ standard headers
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

// Google Benchmark headers
#include <benchmark/benchmark.h>

// alpaka headers
#include <alpaka/alpaka.hpp>

// benchmark headers
#include "common/inputs.h"

namespace benchmark {

  // Outputs per iteration
  constexpr std::size_t kRepeat = 4096;
  constexpr double kMinRunSeconds = 0.5;

  // Dependent steps per iteration
  constexpr std::size_t kLatencySteps = kRepeat;

  constexpr std::uint32_t kThreadsPerBlock = 256u;
  constexpr std::uint32_t kBlocks = 256u;

  // WARN: RegisterBenchmark(lambda) inside a generic lambda via std::apply can
  // skip benchmark::internal::LambdaBenchmark<...> virtual emission on clang 22,
  // causing undefined link symbols. Dispatch via index_sequence in a plain func.
  template <typename T_Fn, typename T_Backends, std::size_t... T_I>
  int for_each_backend_impl(T_Fn const& fn, T_Backends const& backends, std::index_sequence<T_I...>) {
    int result = 0;
    ((result = static_cast<bool>(fn(std::get<T_I>(backends))) ? 1 : result), ...);
    return result;
  }

  // Iterate over the enabled backends
  template <typename T_Fn, typename T_Backends>
  int for_each_backend(T_Fn const& fn, T_Backends const& backends) {
    return for_each_backend_impl(fn, backends, std::make_index_sequence<std::tuple_size_v<T_Backends>>{});
  }

  template <typename T_Backend>
  std::string backend_label(T_Backend const& backend) {
    return std::string(alpaka::getApi(backend).getName()) + "/" + std::string(alpaka::getExecutor(backend).getName());
  }

  // ---------------------------------------------------------------------------
  // Benchmark.
  // ---------------------------------------------------------------------------
  template <typename T_Out, std::size_t M, typename T_Op, typename... T_In>
  struct BenchmarkKernel {
    T_Op op{};
    std::size_t n{};
    std::int32_t lo{};
    std::int32_t span{};

    template <typename T_Acc, std::size_t... K>
    ALPAKA_FN_HOST_ACC void run(T_Acc const& acc, std::index_sequence<K...>) const {
      // One shared array per input, K makes each declaration unique within the kernel
      std::tuple<std::array<T_In, M>&...> sh{alpaka::onAcc::declareSharedVar<std::array<T_In, M>, K>(acc)...};

      auto const tid =
          static_cast<std::size_t>(acc.getIdxWithin(alpaka::onAcc::origin::block, alpaka::onAcc::unit::threads)[0]);
      auto const tpb =
          static_cast<std::size_t>(acc.getExtentsOf(alpaka::onAcc::origin::block, alpaka::onAcc::unit::threads)[0]);
      auto const gid =
          static_cast<std::size_t>(acc.getIdxWithin(alpaka::onAcc::origin::grid, alpaka::onAcc::unit::threads)[0]);
      auto const gstride =
          static_cast<std::size_t>(acc.getExtentsOf(alpaka::onAcc::origin::grid, alpaka::onAcc::unit::threads)[0]);

      // Generate the inputs directly in shared memory
      auto generate = [&](auto& dst, std::uint32_t input) {
        for (std::size_t j = tid; j < M; j += tpb) {
          dst[j] = inputValue<std::remove_cvref_t<decltype(dst[j])>>(j, input, lo, span);
        }
      };
      (generate(std::get<K>(sh), static_cast<std::uint32_t>(K)), ...);
      alpaka::onAcc::syncBlockThreads(acc);

      // Grid-stride loop
      float local = 0.0f;
      for (std::size_t i = gid; i < n; i += gstride) {
        local += static_cast<float>(static_cast<T_Out>(op(std::get<K>(sh)[i % M]...)));
      }

      // Keep the sum alive, so the loop cannot be removed
      volatile float result = local;
      (void)result;
    }

    template <typename T_Acc>
    ALPAKA_FN_HOST_ACC void operator()(T_Acc const& acc) const {
      run(acc, std::index_sequence_for<T_In...>{});
    }
  };

  // Benchmark one variant on one backend
  template <typename T_Out, typename... T_In, typename T_Op, typename T_Backend>
  void bmBenchmark(
      benchmark::State& state, T_Backend backend, std::size_t n, T_Op op, std::int32_t lo, std::int32_t hi) {
    auto devSpec = alpaka::onHost::DeviceSpec{backend};
    auto devSelector = alpaka::onHost::makeDeviceSelector(devSpec);
    if (!devSelector.isAvailable()) {
      state.SkipWithError("Device unavailable");
      return;
    }

    auto dev = devSelector.makeDevice(0);
    auto queue = dev.makeQueue(alpaka::onHost::QueuePolicyList{alpaka::timing::enabled});
    auto executor = getExecutor(backend);

    using Kernel = BenchmarkKernel<T_Out, kSharedInputCount, T_Op, T_In...>;
    Kernel kernel{op, n, lo, hi - lo};

    auto frameSpec = alpaka::onHost::FrameSpec{kBlocks, alpaka::CVec<std::uint32_t, kThreadsPerBlock>{}, executor};
    auto eventStart = dev.makeEvent(alpaka::onHost::EventPolicyList{alpaka::timing::enabled});
    auto eventEnd = dev.makeEvent(alpaka::onHost::EventPolicyList{alpaka::timing::enabled});

    auto runBenchmark = [&queue, &frameSpec, &kernel] { queue.enqueue(frameSpec, kernel); };

    // Warmup
    runBenchmark();
    alpaka::onHost::wait(queue);

    // Timed runs
    for (auto _ : state) {
      // Fallback to wall clock if the device event timer reports zero
      auto const wallStart = std::chrono::steady_clock::now();

      queue.enqueue(eventStart);
      runBenchmark();
      queue.enqueue(eventEnd);

      auto const elapsed = alpaka::onHost::getElapsedTime(eventStart, eventEnd);
      double seconds = elapsed.count();
      if (!(seconds > 0.0))
        seconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - wallStart).count();

      // Report the time per output
      state.SetIterationTime(seconds / static_cast<double>(n));
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()));
  }

  inline std::size_t workItems() {
    return kSharedInputCount * kRepeat;
  }

  // Register one benchmark per enabled backend and executor. The input range comes from the operation.
  template <typename T_Out, typename... T_In, typename T_Op>
  void registerBenchmark(const std::string& label, T_Op op, std::size_t n) {
    constexpr std::int32_t lo = inputRangeOf<T_Op>().lo;
    constexpr std::int32_t hi = inputRangeOf<T_Op>().hi;
    auto backends = alpaka::onHost::allBackends(alpaka::onHost::enabledDeviceSpecs, alpaka::exec::enabledExecutors);
    for_each_backend(
        [=](auto backend) -> int {
          std::string const name = "BM_" + label + "/" + backend_label(backend);
          benchmark::RegisterBenchmark(
              name.c_str(), [=](benchmark::State& st) { bmBenchmark<T_Out, T_In...>(st, backend, n, op, lo, hi); })
              ->UseManualTime()
              ->MinTime(kMinRunSeconds / static_cast<double>(n));
          return 0;
        },
        backends);
  }

  // ---------------------------------------------------------------------------
  // Latency
  // ---------------------------------------------------------------------------
  // One step of the chain
  template <typename T, typename T_Op, std::size_t N, std::size_t... I>
  ALPAKA_FN_HOST_ACC inline T latencyStep(T_Op const& op,
                                          T x,
                                          std::array<T, N> const& extra,
                                          std::index_sequence<I...>) {
    return static_cast<T>(op(x, extra[I]...));
  }

  template <typename T, typename T_Op, std::size_t N, std::size_t Steps>
  struct LatencyKernel {
    T_Op op{};
    std::array<T, N> extra{};
    std::int32_t lo{};
    std::int32_t span{};

    template <typename T_Acc>
    ALPAKA_FN_HOST_ACC void operator()(T_Acc const& acc) const {
      // Only one thread does the work
      if (static_cast<std::size_t>(acc.getIdxWithin(alpaka::onAcc::origin::grid, alpaka::onAcc::unit::threads)[0]) !=
          0) {
        return;
      }
      T x = inputValue<T>(7, 0u, lo, span);
      for (std::size_t s = 0; s < Steps; ++s) {
        x = latencyStep<T>(op, x, extra, std::make_index_sequence<N>{});
      }
      // Keep the chain alive, so the loop cannot be removed
      volatile T result = x;
      (void)result;
    }
  };

  template <typename T, typename T_Op, std::size_t N, typename T_Backend>
  void bmLatency(
      benchmark::State& state, T_Backend backend, T_Op op, std::array<T, N> extra, std::int32_t lo, std::int32_t hi) {
    auto devSpec = alpaka::onHost::DeviceSpec{backend};
    auto devSelector = alpaka::onHost::makeDeviceSelector(devSpec);
    if (!devSelector.isAvailable()) {
      state.SkipWithError("Device unavailable");
      return;
    }

    auto dev = devSelector.makeDevice(0);
    auto queue = dev.makeQueue(alpaka::onHost::QueuePolicyList{alpaka::timing::enabled});
    auto executor = getExecutor(backend);

    LatencyKernel<T, T_Op, N, kLatencySteps> kernel{op, extra, lo, hi - lo};
    auto frameSpec = alpaka::onHost::FrameSpec{1u, alpaka::CVec<std::uint32_t, 1u>{}, executor};

    auto runBenchmark = [&queue, &frameSpec, &kernel] { queue.enqueue(frameSpec, kernel); };

    auto eventStart = dev.makeEvent(alpaka::onHost::EventPolicyList{alpaka::timing::enabled});
    auto eventEnd = dev.makeEvent(alpaka::onHost::EventPolicyList{alpaka::timing::enabled});

    // Warmup
    runBenchmark();
    alpaka::onHost::wait(queue);

    // Timed runs
    for (auto _ : state) {
      // Fallback to wall clock if the device event timer reports zero
      auto const wallStart = std::chrono::steady_clock::now();

      queue.enqueue(eventStart);
      runBenchmark();
      queue.enqueue(eventEnd);

      auto const elapsed = alpaka::onHost::getElapsedTime(eventStart, eventEnd);
      double seconds = elapsed.count();
      if (!(seconds > 0.0))
        seconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - wallStart).count();

      // Time per dependent step
      state.SetIterationTime(seconds / static_cast<double>(kLatencySteps));
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()));
  }

  // Register one latency benchmark per enabled backend and executor
  template <typename T, typename T_Op, typename... T_Extra>
  void registerLatencyBenchmark(const std::string& label, T_Op op, T_Extra... extras) {
    constexpr std::int32_t lo = inputRangeOf<T_Op>().lo;
    constexpr std::int32_t hi = inputRangeOf<T_Op>().hi;
    std::array<T, sizeof...(T_Extra)> const extra{static_cast<T>(extras)...};
    auto backends = alpaka::onHost::allBackends(alpaka::onHost::enabledDeviceSpecs, alpaka::exec::enabledExecutors);
    for_each_backend(
        [=](auto backend) -> int {
          std::string const name = "BM_latency_" + label + "/" + backend_label(backend);
          benchmark::RegisterBenchmark(name.c_str(),
                                       [=](benchmark::State& st) { bmLatency<T>(st, backend, op, extra, lo, hi); })
              ->UseManualTime()
              ->MinTime(kMinRunSeconds / static_cast<double>(kLatencySteps));
          return 0;
        },
        backends);
  }

}  // namespace benchmark
