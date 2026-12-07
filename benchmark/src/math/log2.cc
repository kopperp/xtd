/*
 * Copyright 2026 European Organization for Nuclear Research (CERN)
 * Authors: Patrick Kopper <patrick.kopper@cern.ch>
 * SPDX-License-Identifier: MPL-2.0
 */

// C++ standard headers
#include <cstddef>

// alpaka headers
#include <alpaka/alpaka.hpp>

// xtd headers
#include "xtd/math/log2.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallLog2 {
    [[maybe_unused]] static constexpr benchmark::InputRange kInputRange{.lo=1, .hi=65504};
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::log2(args...);
    }
  };

  struct CallLog2f {
    [[maybe_unused]] static constexpr benchmark::InputRange kInputRange{.lo=1, .hi=65504};
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::log2f(args...);
    }
  };

  struct CallLog2f16 {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::log2f16(args...);
    }
  };

}  // namespace

namespace math::log2 {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<xtd::float16_t, xtd::float16_t>("log2_f16", CallLog2{}, n);
    benchmark::registerBenchmark<float, float>("log2_f32", CallLog2{}, n);
    benchmark::registerBenchmark<double, double>("log2_f64", CallLog2{}, n);
    benchmark::registerBenchmark<double, int>("log2_f64_i32", CallLog2{}, n);
    benchmark::registerBenchmark<float, double>("log2f_f32_f64", CallLog2f{}, n);
    benchmark::registerBenchmark<float, int>("log2f_f32_i32", CallLog2f{}, n);
    benchmark::registerBenchmark<xtd::float16_t, float>("log2f16_f16_f32", CallLog2f16{}, n);
    benchmark::registerBenchmark<xtd::float16_t, double>("log2f16_f16_f64", CallLog2f16{}, n);

    // Latency with one thread on dependent chain
    benchmark::registerLatencyBenchmark<xtd::float16_t>("log2_f16", CallLog2{});
    benchmark::registerLatencyBenchmark<float>("log2_f32", CallLog2{});
    benchmark::registerLatencyBenchmark<double>("log2_f64", CallLog2{});
  }

}  // namespace math::log2
