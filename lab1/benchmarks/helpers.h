#pragma once

#include "idictionary.h"

#include <chrono>
#include <cstddef>
#include <vector>

class Timer {
    using Clock = std::chrono::steady_clock;
    Clock::time_point started_;

  public:
    void start() { started_ = Clock::now(); }

    double stop() const {
        return std::chrono::duration<double, std::nano>(Clock::now() - started_).count();
    }
};

struct Measurement {
    const char* operation;
    const char* model;
    int count;
    std::size_t operations;
    double median_ns;
    double minimum_ns;
    double maximum_ns;
};

// Раздельная компиляция сохраняет обращения к данным внутри коротких замеров.
void keep_address(const void* address);
const IDictionary<int, int>& dictionary_interface(const IDictionary<int, int>& dictionary);

std::vector<Measurement> run_benchmarks();

