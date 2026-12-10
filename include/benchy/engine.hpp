#pragma once
#include "benchmark/utils.h"
#include <benchmark/benchmark.h>
#include <concepts>
#include <iostream>
#include <string>
#include <type_traits>
#include <utility>

#define LOG(str) std::cout << str << std::endl

namespace benchy {
template <typename Fn, typename... Args>
    requires std::invocable<const std::decay_t<Fn>&,
                            const std::decay_t<Args>&...>
auto add(std::string bench_name, Fn&& callable, Args&&... args) {
    return benchmark::RegisterBenchmark(
        bench_name,
        [fn = std::forward<Fn>(callable),
         ... params = std::forward<Args>(args)](benchmark::State& state) {
            for (auto _ : state) {
                if constexpr (std::is_void_v<decltype(std::invoke(
                                  fn, params...))>) {
                    std::invoke(fn, params...);
                } else {
                    benchmark::DoNotOptimize(std::invoke(fn, params...));
                }
            }
        });
}

template <typename Fn, typename... Args>
    requires std::invocable<const std::decay_t<Fn>&, const std::int64_t&,
                            const std::decay_t<Args>&...>
auto add_range(std::string bench_name, Fn&& callable, Args&&... args) {
    return benchmark::RegisterBenchmark(
        bench_name,
        [fn = std::forward<Fn>(callable),
         ... params = std::forward<Args>(args)](benchmark::State& state) {
            const auto range = state.range(0);
            for (auto _ : state) {
                if constexpr (std::is_void_v<decltype(std::invoke(
                                  fn, range, params...))>) {
                    std::invoke(fn, range, params...);
                } else {
                    benchmark::DoNotOptimize(std::invoke(fn, range, params...));
                }
            }
        });
}

template <typename SetupFn, typename Fn, typename... Args>
    requires std::invocable<const std::decay_t<SetupFn>&,
                            const std::int64_t&> &&
             std::invocable<
                 const std::decay_t<Fn>&,
                 const std::decay_t<std::invoke_result_t<
                     const std::decay_t<SetupFn>&, const std::int64_t&>&>,
                 const std::decay_t<Args>&...>
auto add_range_setup(std::string bench_name, SetupFn&& setup_callable,
                     Fn&& callable, Args&&... args) {
    return benchmark::RegisterBenchmark(
        bench_name,
        [setup = std::forward<SetupFn>(setup_callable),
         fn = std::forward<Fn>(callable),
         ... params = std::forward<Args>(args)](benchmark::State& state) {
            auto setup_arg = std::invoke(setup, state.range(0));
            for (auto _ : state) {
                if constexpr (std::is_void_v<decltype(std::invoke(
                                  fn, setup_arg, params...))>) {
                    std::invoke(fn, setup_arg, params...);
                } else {
                    benchmark::DoNotOptimize(
                        std::invoke(fn, setup_arg, params...));
                }
            }
        });
}

void run();

void run(int* argc, char** argv);
} // namespace benchy