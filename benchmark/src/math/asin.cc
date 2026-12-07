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
#include "xtd/math/asin.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallAsin {
    [[maybe_unused]] static constexpr benchmark::InputRange kInputRange{.lo=-1, .hi=2};
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::asin(args...);
    }
  };

  struct CallAsinf {
    [[maybe_unused]] static constexpr benchmark::InputRange kInputRange{.lo=-1, .hi=2};
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::asinf(args...);
    }
  };

  struct CallAsinf16 {
    [[maybe_unused]] static constexpr benchmark::InputRange kInputRange{.lo=-1, .hi=2};
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::asinf16(args...);
    }
  };

}  // namespace

namespace math::asin {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<xtd::float16_t, xtd::float16_t>("asin_f16", CallAsin{}, n);
    benchmark::registerBenchmark<float, float>("asin_f32", CallAsin{}, n);
    benchmark::registerBenchmark<double, double>("asin_f64", CallAsin{}, n);
    benchmark::registerBenchmark<double, int>("asin_f64_i32", CallAsin{}, n);
    benchmark::registerBenchmark<float, double>("asinf_f32_f64", CallAsinf{}, n);
    benchmark::registerBenchmark<float, int>("asinf_f32_i32", CallAsinf{}, n);
    benchmark::registerBenchmark<xtd::float16_t, float>("asinf16_f16_f32", CallAsinf16{}, n);
    benchmark::registerBenchmark<xtd::float16_t, double>("asinf16_f16_f64", CallAsinf16{}, n);

    // Latency with one thread on dependent chain
    benchmark::registerLatencyBenchmark<xtd::float16_t>("asin_f16", CallAsin{});
    benchmark::registerLatencyBenchmark<float>("asin_f32", CallAsin{});
    benchmark::registerLatencyBenchmark<double>("asin_f64", CallAsin{});
  }

}  // namespace math::asin
