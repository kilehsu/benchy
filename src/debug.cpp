#include "benchmark/benchmark_api.h"
#include "benchmark/utils.h"
#include <benchmark/benchmark.h>
#include <benchy/engine.hpp>
#include <cstddef>
#include <numeric>
#include <random>
#include <vector>

constexpr unsigned int seed = 42;

// 2. Initialize the generator with the fixed seed
std::mt19937 gen(seed);

// 3. Define the distribution (inclusive: 1 to 100)
std::uniform_int_distribution<> distr(1, 1024);

std::vector<int> generate_vector(std::size_t n) {
    std::vector<int> res;
    res.reserve(n);

    for (std::size_t i = 0; i < n; ++i) {
        res.emplace_back(distr(gen));
    }

    return res;
}

int get_ptr_total(const auto& vec) {
    return std::accumulate(vec.begin(), vec.end(), 0);
}

int main(int argc, char** argv) {
    auto vec = generate_vector(2048);
    auto get_total = [vec]() {
        return std::accumulate(vec.begin(), vec.end(), 0);
    };
    auto get_total_void = [vec]() {
        std::accumulate(vec.begin(), vec.end(), 0);
    };

    benchy::add(get_total);
    benchy::add(get_total_void);
    benchmark::Initialize(&argc, argv);
    benchmark::RunSpecifiedBenchmarks();
    benchmark::Shutdown();
    return 0;
}