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
#include "xtd/math/cosh.h"

// benchmark headers
#include "common/benchmark.h"

namespace {

  struct CallCosh {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::cosh(args...);
    }
  };

  struct CallCoshf {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::coshf(args...);
    }
  };

  struct CallCoshf16 {
    ALPAKA_FN_HOST_ACC constexpr auto operator()(auto const&... args) const {
      return xtd::coshf16(args...);
    }
  };

}  // namespace

namespace math::cosh {

  // Called from the generated registry, before the benchmarks run
  void registerBenchmarks() {
    std::size_t const n = benchmark::workItems();

    benchmark::registerBenchmark<xtd::float16_t, xtd::float16_t>("cosh_f16", CallCosh{}, n);
    benchmark::registerBenchmark<float, float>("cosh_f32", CallCosh{}, n);
    benchmark::registerBenchmark<double, double>("cosh_f64", CallCosh{}, n);
    benchmark::registerBenchmark<double, int>("cosh_f64_i32", CallCosh{}, n);
    benchmark::registerBenchmark<float, double>("coshf_f32_f64", CallCoshf{}, n);
    benchmark::registerBenchmark<float, int>("coshf_f32_i32", CallCoshf{}, n);
    benchmark::registerBenchmark<xtd::float16_t, float>("coshf16_f16_f32", CallCoshf16{}, n);
    benchmark::registerBenchmark<xtd::float16_t, double>("coshf16_f16_f64", CallCoshf16{}, n);

    // Latency with one thread on dependent chain
    benchmark::registerLatencyBenchmark<xtd::float16_t>("cosh_f16", CallCosh{});
    benchmark::registerLatencyBenchmark<float>("cosh_f32", CallCosh{});
    benchmark::registerLatencyBenchmark<double>("cosh_f64", CallCosh{});
  }

}  // namespace math::cosh
