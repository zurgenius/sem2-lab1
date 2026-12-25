#pragma once

#include "input.h"

#include <chrono>
#include <stdexcept>
#include <string>

class Timer {
    using Clock = std::chrono::steady_clock;
    Clock::time_point started_;

  public:
    void start() { started_ = Clock::now(); }

    double stop() const {
        return std::chrono::duration<double, std::nano>(Clock::now() - started_).count();
    }
};

void check(bool matches, const std::string &operation);

double add_dictionary(const Input &input);
double contains_dictionary_hits(const Input &input);
double contains_dictionary_misses(const Input &input);
double get_dictionary(const Input &input);
double set_dictionary(const Input &input);
double remove_dictionary(const Input &input);
double lower_dictionary(const Input &input);
double upper_dictionary(const Input &input);
double count_dictionary(const Input &input);
double count_control(const Input &input);
double capacity_dictionary(const Input &input);
double add_map(const Input &input);
double contains_map_hits(const Input &input);
double contains_map_misses(const Input &input);
double get_map(const Input &input);
double set_map(const Input &input);
double remove_map(const Input &input);
double lower_map(const Input &input);
double upper_map(const Input &input);
double count_map(const Input &input);
double map_tree(const Input &input);
double where_tree(const Input &input);
double reduce_tree(const Input &input);
