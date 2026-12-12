#pragma once

#include "timing.h"

#include <algorithm>
#include <string>
#include <vector>

struct Measurement {
    std::string operation;
    int count;
    double median_ms;
    double minimum_ms;
    double maximum_ms;
};

template <class Action> Measurement measure(const char* operation, int count, int repeats, Action action) {
    std::vector<double> samples;
    for (int run = 0; run < repeats; ++run) {
        samples.push_back(action());
    }
    std::sort(samples.begin(), samples.end());
    return {operation, count, samples[samples.size() / 2], samples.front(), samples.back()};
}

