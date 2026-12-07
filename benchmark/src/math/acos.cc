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
#include "xtd/math/acos.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallAcos {
    [[maybe_unused]] static constexpr benchmark::InputRange kInputRange{.lo=-1, .hi=2};
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::acos(args...);
    }
  };

  struct CallAcosf {
    [[maybe_unused]] static constexpr benchmark::InputRange kInputRange{.lo=-1, .hi=2};
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::acosf(args...);
    }
  };

  struct CallAcosf16 {
    [[maybe_unused]] static constexpr benchmark::InputRange kInputRange{.lo=-1, .hi=2};
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::acosf16(args...);
    }
  };

}  // namespace

namespace math::acos {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<xtd::float16_t, xtd::float16_t>("acos_f16", CallAcos{}, n);
    benchmark::registerBenchmark<float, float>("acos_f32", CallAcos{}, n);
    benchmark::registerBenchmark<double, double>("acos_f64", CallAcos{}, n);
    benchmark::registerBenchmark<double, int>("acos_f64_i32", CallAcos{}, n);
    benchmark::registerBenchmark<float, double>("acosf_f32_f64", CallAcosf{}, n);
    benchmark::registerBenchmark<float, int>("acosf_f32_i32", CallAcosf{}, n);
    benchmark::registerBenchmark<xtd::float16_t, float>("acosf16_f16_f32", CallAcosf16{}, n);
    benchmark::registerBenchmark<xtd::float16_t, double>("acosf16_f16_f64", CallAcosf16{}, n);

    // Latency with one thread on dependent chain
    benchmark::registerLatencyBenchmark<xtd::float16_t>("acos_f16", CallAcos{});
    benchmark::registerLatencyBenchmark<float>("acos_f32", CallAcos{});
    benchmark::registerLatencyBenchmark<double>("acos_f64", CallAcos{});
  }

}  // namespace math::acos
