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
#include "xtd/math/log10.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallLog10 {
    [[maybe_unused]] static constexpr benchmark::InputRange kInputRange{.lo=1, .hi=65504};
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::log10(args...);
    }
  };

  struct CallLog10f {
    [[maybe_unused]] static constexpr benchmark::InputRange kInputRange{.lo=1, .hi=65504};
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::log10f(args...);
    }
  };

  struct CallLog10f16 {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::log10f16(args...);
    }
  };

}  // namespace

namespace math::log10 {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<xtd::float16_t, xtd::float16_t>("log10_f16", CallLog10{}, n);
    benchmark::registerBenchmark<float, float>("log10_f32", CallLog10{}, n);
    benchmark::registerBenchmark<double, double>("log10_f64", CallLog10{}, n);
    benchmark::registerBenchmark<double, int>("log10_f64_i32", CallLog10{}, n);
    benchmark::registerBenchmark<float, double>("log10f_f32_f64", CallLog10f{}, n);
    benchmark::registerBenchmark<float, int>("log10f_f32_i32", CallLog10f{}, n);
    benchmark::registerBenchmark<xtd::float16_t, float>("log10f16_f16_f32", CallLog10f16{}, n);
    benchmark::registerBenchmark<xtd::float16_t, double>("log10f16_f16_f64", CallLog10f16{}, n);

    // Latency with one thread on dependent chain
    benchmark::registerLatencyBenchmark<xtd::float16_t>("log10_f16", CallLog10{});
    benchmark::registerLatencyBenchmark<float>("log10_f32", CallLog10{});
    benchmark::registerLatencyBenchmark<double>("log10_f64", CallLog10{});
  }

}  // namespace math::log10
