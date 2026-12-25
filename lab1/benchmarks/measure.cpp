#include "measure.h"

#include <algorithm>
#include <iterator>
#include <stdexcept>

const int repeats = 7;

struct Samples {
    double time[repeats];
};

Measurement summarize(const std::string &operation, const std::string &model, int count,
                      int operations, Samples &samples) {
    std::sort(std::begin(samples.time), std::end(samples.time));
    return {operation,
            model,
            count,
            operations,
            samples.time[repeats / 2] / operations,
            samples.time[0] / operations,
            samples.time[repeats - 1] / operations};
}

void compare(Results &results, const std::string &operation, int operations,
             const Experiment &dictionary, const Experiment &standard_map, const Input &input) {
    if (operations <= 0 || operations > max_count) {
        throw std::invalid_argument("Некорректное число операций в серии");
    }
    Samples dictionary_samples;
    Samples map_samples;
    dictionary(input);
    standard_map(input);
    for (int run = 0; run < repeats; ++run) {
        if (run % 2 == 0) {
            map_samples.time[run] = standard_map(input);
            dictionary_samples.time[run] = dictionary(input);
        } else {
            dictionary_samples.time[run] = dictionary(input);
            map_samples.time[run] = standard_map(input);
        }
    }
    results.append(
        summarize(operation, "TreeDictionary", input.count, operations, dictionary_samples));
    results.append(summarize(operation, "std::map", input.count, operations, map_samples));
}

void measure(Results &results, const std::string &operation, const std::string &model,
             int operations, const Experiment &experiment, const Input &input) {
    if (operations <= 0 || operations > max_count) {
        throw std::invalid_argument("Некорректное число операций в серии");
    }
    Samples samples;
    experiment(input);
    for (int run = 0; run < repeats; ++run) {
        samples.time[run] = experiment(input);
    }
    results.append(summarize(operation, model, input.count, operations, samples));
}
