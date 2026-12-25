#include "experiments.h"
#include <map>

void observe(const std::map<int, int> &);

namespace {
void fill(std::map<int, int> &dictionary, const Input &input) {
    for (int index = 0; index < input.count; ++index) {
        const auto &entry = input.entries[index];
        dictionary.emplace(entry.key, entry.value);
    }
}

double contains_map(const Input &input, bool hits) {
    std::map<int, int> dictionary;
    fill(dictionary, input);
    const auto &queries = hits ? input.hits : input.misses;
    std::size_t found = 0;
    Timer timer;
    timer.start();
    for (int key : queries) {
        found += dictionary.contains(key);
    }
    double time = timer.stop();

    check(found == (hits ? query_count : 0), "std::map::contains");
    return time;
}
} // namespace

double add_map(const Input &input) {
    std::map<int, int> dictionary;
    Timer timer;
    timer.start();
    for (int index = 0; index < input.count; ++index) {
        const auto &entry = input.entries[index];
        dictionary.emplace(entry.key, entry.value);
    }
    double time = timer.stop();

    check(dictionary.size() == static_cast<std::size_t>(input.count), "std::map::emplace");
    for (int index = 0; index < input.count; ++index) {
        const auto &entry = input.entries[index];
        check(dictionary.at(entry.key) == entry.value, "std::map::emplace");
    }
    return time;
}

double contains_map_hits(const Input &input) { return contains_map(input, true); }

double contains_map_misses(const Input &input) { return contains_map(input, false); }

double get_map(const Input &input) {
    std::map<int, int> dictionary;
    fill(dictionary, input);
    std::int64_t sum = 0;
    Timer timer;
    timer.start();
    for (int key : input.hits) {
        sum += dictionary.at(key);
    }
    double time = timer.stop();

    check(sum == input.read_sum, "std::map::at");
    return time;
}

double set_map(const Input &input) {
    std::map<int, int> dictionary;
    fill(dictionary, input);
    Timer timer;
    timer.start();
    for (int index = 0; index < input.count; ++index) {
        const auto &entry = input.updates[index];
        dictionary.at(entry.key) = entry.value;
    }
    double time = timer.stop();

    check(dictionary.size() == static_cast<std::size_t>(input.count),
          "std::map::at с присваиванием");
    for (int index = 0; index < input.count; ++index) {
        const auto &entry = input.updates[index];
        check(dictionary.at(entry.key) == entry.value, "std::map::at с присваиванием");
    }
    return time;
}

double remove_map(const Input &input) {
    std::map<int, int> dictionary;
    fill(dictionary, input);
    Timer timer;
    timer.start();
    for (int index = 0; index < input.count; ++index) {
        int key = input.erase_order[index];
        dictionary.erase(key);
    }
    double time = timer.stop();

    check(dictionary.empty(), "std::map::erase");
    return time;
}

double lower_map(const Input &input) {
    std::map<int, int> dictionary;
    fill(dictionary, input);
    std::int64_t sum = 0;
    Timer timer;
    timer.start();
    for (int key : input.bounds) {
        sum += dictionary.lower_bound(key)->second;
    }
    double time = timer.stop();

    check(sum == input.lower_sum, "std::map::lower_bound");
    return time;
}

double upper_map(const Input &input) {
    std::map<int, int> dictionary;
    fill(dictionary, input);
    std::int64_t sum = 0;
    Timer timer;
    timer.start();
    for (int key : input.bounds) {
        sum += dictionary.upper_bound(key)->second;
    }
    double time = timer.stop();

    check(sum == input.upper_sum, "std::map::upper_bound");
    return time;
}

double count_map(const Input &input) {
    std::map<int, int> dictionary;
    fill(dictionary, input);
    std::size_t sum = 0;
    Timer timer;
    timer.start();
    for (int index = 0; index < query_count; ++index) {
        observe(dictionary);
        sum += dictionary.size();
    }
    double time = timer.stop();

    check(sum == static_cast<std::size_t>(input.count) * query_count, "std::map::size");
    return time;
}
