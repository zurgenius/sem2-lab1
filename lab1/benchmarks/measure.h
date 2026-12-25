#pragma once

#include "input.h"
#include "linked_list.h"

#include <functional>
#include <string>

struct Measurement {
    std::string operation;
    std::string model;
    int count;
    std::size_t operations;
    double median_ns;
    double minimum_ns;
    double maximum_ns;
};

using Results = LinkedList<Measurement>;
using Experiment = std::function<double(const Input &)>;

void compare(Results &results, const std::string &operation, std::size_t operations,
             const Experiment &dictionary, const Experiment &standard_map, const Input &input);
void measure(Results &results, const std::string &operation, const std::string &model,
             std::size_t operations, const Experiment &experiment, const Input &input);
