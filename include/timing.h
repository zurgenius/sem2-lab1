#pragma once

#include <chrono>

template <class Action> double elapsed(Action action) {
    auto start = std::chrono::steady_clock::now();
    action();
    auto end = std::chrono::steady_clock::now();
    return std::chrono::duration<double, std::milli>(end - start).count();
}
