#pragma once
#include "benchmark/state.h"
#include "benchmark/utils.h"
#include <benchmark/benchmark.h>
#include <concepts>
#include <iostream>
#include <type_traits>

#define LOG(str) std::cout << str << std::endl

namespace benchy {
template <typename T, typename... Args>
    requires std::invocable<T, Args...>
void add(T callable, Args... args) {
    using ReturnType = std::invoke_result_t<T, Args...>;

    benchmark::RegisterBenchmark(
        "foo",
        [callable](benchmark::State& state, auto... inputs) {
            if constexpr (std::is_void_v<ReturnType>) {
                LOG("this is void");
                for (auto _ : state) {
                    callable(inputs...);
                }
            } else {
                LOG("this is not void");
                for (auto _ : state) {
                    auto res = callable(inputs...);
                    benchmark::DoNotOptimize(res);
                }
            }
        },
        args...);
}
} // namespace benchy