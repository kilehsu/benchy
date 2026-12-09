#include "benchmark/benchmark_api.h"
#include <benchmark/benchmark.h>
#include <benchy/engine.hpp>

void benchy::run() { run(nullptr, nullptr); }

void benchy::run(int* argc, char** argv) {
    benchmark::Initialize(argc, argv);
    benchmark::RunSpecifiedBenchmarks();
    benchmark::Shutdown();
}