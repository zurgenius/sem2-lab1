#include "helpers.h"
#include "tree_dictionary.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <functional>
#include <limits>
#include <map>
#include <random>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {
const int repeats = 7;
const int query_count = 4096;
const char* dictionary_model = "TreeDictionary";
const char* map_model = "std::map";
const char* avl_model = "AVLTree";
const char* control_model = "Контрольный цикл";

struct Input {
    std::vector<std::pair<int, int>> entries;
    std::vector<std::pair<int, int>> updates;
    std::vector<int> erase_order;
    std::vector<int> hits;
    std::vector<int> misses;
    std::vector<int> bounds;
    std::int64_t read_sum = 0;
    std::int64_t lower_sum = 0;
    std::int64_t upper_sum = 0;
};

Input make_input(int count) {
    Input input;
    std::mt19937 random(42);
    for (int index = 0; index < count; ++index) {
        input.entries.push_back({2 * index, index + 1});
        input.updates.push_back({2 * index, count + index + 1});
        input.erase_order.push_back(2 * index);
    }
    std::shuffle(input.entries.begin(), input.entries.end(), random);
    std::shuffle(input.updates.begin(), input.updates.end(), random);
    std::shuffle(input.erase_order.begin(), input.erase_order.end(), random);

    std::uniform_int_distribution<int> entry_index(0, count - 1);
    std::uniform_int_distribution<int> bound_index(0, count - 2);
    std::uniform_int_distribution<int> parity(0, 1);
    for (int index = 0; index < query_count; ++index) {
        int hit = entry_index(random);
        input.hits.push_back(2 * hit);
        input.read_sum += hit + 1;
        input.misses.push_back(2 * entry_index(random) + 1);

        int bound = bound_index(random);
        int between = parity(random);
        input.bounds.push_back(2 * bound + between);
        input.lower_sum += bound + 1 + between;
        input.upper_sum += bound + 2;
    }
    return input;
}

void check(bool matches, const char* operation) {
    if (!matches) {
        throw std::runtime_error(std::string("Неверный результат замера: ") + operation);
    }
}

void fill(TreeDictionary<int, int>& dictionary, const Input& input) {
    for (const std::pair<int, int>& entry : input.entries) {
        dictionary.Add(entry.first, entry.second);
    }
}

void fill(std::map<int, int>& dictionary, const Input& input) {
    for (const std::pair<int, int>& entry : input.entries) {
        dictionary.emplace(entry.first, entry.second);
    }
}

void fill(AVLTree<int>& tree, const Input& input) {
    for (const std::pair<int, int>& entry : input.entries) {
        tree.insert(entry.first);
    }
}

double add_dictionary(const Input& input) {
    TreeDictionary<int, int> dictionary;
    Timer timer;
    timer.start();
    for (const std::pair<int, int>& entry : input.entries) {
        dictionary.Add(entry.first, entry.second);
    }
    double time = timer.stop();

    check(dictionary.GetCount() == input.entries.size(), "TreeDictionary::Add");
    for (const std::pair<int, int>& entry : input.entries) {
        check(dictionary.Get(entry.first) == entry.second, "TreeDictionary::Add");
    }
    return time;
}

double add_map(const Input& input) {
    std::map<int, int> dictionary;
    Timer timer;
    timer.start();
    for (const std::pair<int, int>& entry : input.entries) {
        dictionary.emplace(entry.first, entry.second);
    }
    double time = timer.stop();

    check(dictionary.size() == input.entries.size(), "std::map::emplace");
    for (const std::pair<int, int>& entry : input.entries) {
        check(dictionary.at(entry.first) == entry.second, "std::map::emplace");
    }
    return time;
}

double contains_dictionary(const Input& input, const std::vector<int>& queries, std::size_t expected) {
    TreeDictionary<int, int> dictionary;
    fill(dictionary, input);
    std::size_t found = 0;
    Timer timer;
    timer.start();
    for (int key : queries) {
        found += dictionary.ContainsKey(key);
    }
    double time = timer.stop();

    check(found == expected, "TreeDictionary::ContainsKey");
    return time;
}

double contains_map(const Input& input, const std::vector<int>& queries, std::size_t expected) {
    std::map<int, int> dictionary;
    fill(dictionary, input);
    std::size_t found = 0;
    Timer timer;
    timer.start();
    for (int key : queries) {
        found += dictionary.contains(key);
    }
    double time = timer.stop();

    check(found == expected, "std::map::contains");
    return time;
}

double contains_dictionary_hits(const Input& input) {
    return contains_dictionary(input, input.hits, input.hits.size());
}

double contains_map_hits(const Input& input) {
    return contains_map(input, input.hits, input.hits.size());
}

double contains_dictionary_misses(const Input& input) {
    return contains_dictionary(input, input.misses, 0);
}

double contains_map_misses(const Input& input) {
    return contains_map(input, input.misses, 0);
}

double get_dictionary(const Input& input) {
    TreeDictionary<int, int> dictionary;
    fill(dictionary, input);
    std::int64_t sum = 0;
    Timer timer;
    timer.start();
    for (int key : input.hits) {
        sum += dictionary.Get(key);
    }
    double time = timer.stop();

    check(sum == input.read_sum, "TreeDictionary::Get");
    return time;
}

double get_map(const Input& input) {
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

double set_dictionary(const Input& input) {
    TreeDictionary<int, int> dictionary;
    fill(dictionary, input);
    Timer timer;
    timer.start();
    for (const std::pair<int, int>& entry : input.updates) {
        dictionary.Set(entry.first, entry.second);
    }
    double time = timer.stop();

    check(dictionary.GetCount() == input.entries.size(), "TreeDictionary::Set");
    for (const std::pair<int, int>& entry : input.updates) {
        check(dictionary.Get(entry.first) == entry.second, "TreeDictionary::Set");
    }
    return time;
}

double set_map(const Input& input) {
    std::map<int, int> dictionary;
    fill(dictionary, input);
    Timer timer;
    timer.start();
    for (const std::pair<int, int>& entry : input.updates) {
        dictionary.at(entry.first) = entry.second;
    }
    double time = timer.stop();

    check(dictionary.size() == input.entries.size(), "std::map::at с присваиванием");
    for (const std::pair<int, int>& entry : input.updates) {
        check(dictionary.at(entry.first) == entry.second, "std::map::at с присваиванием");
    }
    return time;
}

double remove_dictionary(const Input& input) {
    TreeDictionary<int, int> dictionary;
    fill(dictionary, input);
    Timer timer;
    timer.start();
    for (int key : input.erase_order) {
        dictionary.Remove(key);
    }
    double time = timer.stop();

    check(dictionary.GetCount() == 0, "TreeDictionary::Remove");
    return time;
}

double remove_map(const Input& input) {
    std::map<int, int> dictionary;
    fill(dictionary, input);
    Timer timer;
    timer.start();
    for (int key : input.erase_order) {
        dictionary.erase(key);
    }
    double time = timer.stop();

    check(dictionary.empty(), "std::map::erase");
    return time;
}

double lower_dictionary(const Input& input) {
    TreeDictionary<int, int> dictionary;
    fill(dictionary, input);
    std::int64_t sum = 0;
    Timer timer;
    timer.start();
    for (int key : input.bounds) {
        sum += dictionary.LowerBound(key);
    }
    double time = timer.stop();

    check(sum == input.lower_sum, "TreeDictionary::LowerBound");
    return time;
}

double lower_map(const Input& input) {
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

double upper_dictionary(const Input& input) {
    TreeDictionary<int, int> dictionary;
    fill(dictionary, input);
    std::int64_t sum = 0;
    Timer timer;
    timer.start();
    for (int key : input.bounds) {
        sum += dictionary.UpperBound(key);
    }
    double time = timer.stop();

    check(sum == input.upper_sum, "TreeDictionary::UpperBound");
    return time;
}

double upper_map(const Input& input) {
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

double count_dictionary(const Input& input) {
    TreeDictionary<int, int> dictionary;
    fill(dictionary, input);
    std::size_t sum = 0;
    Timer timer;
    timer.start();
    for (int index = 0; index < query_count; ++index) {
        keep_address(&dictionary);
        sum += dictionary.GetCount();
    }
    double time = timer.stop();

    check(sum == input.entries.size() * query_count, "TreeDictionary::GetCount");
    return time;
}

double count_map(const Input& input) {
    std::map<int, int> dictionary;
    fill(dictionary, input);
    std::size_t sum = 0;
    Timer timer;
    timer.start();
    for (int index = 0; index < query_count; ++index) {
        keep_address(&dictionary);
        sum += dictionary.size();
    }
    double time = timer.stop();

    check(sum == input.entries.size() * query_count, "std::map::size");
    return time;
}

double count_control(const Input& input) {
    std::size_t count = input.entries.size();
    std::size_t sum = 0;
    Timer timer;
    timer.start();
    for (int index = 0; index < query_count; ++index) {
        keep_address(&count);
        sum += count;
    }
    double time = timer.stop();

    check(sum == input.entries.size() * query_count, "контрольный цикл");
    return time;
}

double capacity_dictionary(const Input& input) {
    TreeDictionary<int, int> dictionary;
    fill(dictionary, input);
    const IDictionary<int, int>& view = dictionary_interface(dictionary);
    std::size_t capacity = 0;
    Timer timer;
    timer.start();
    for (int index = 0; index < query_count; ++index) {
        capacity = view.GetCapacity();
    }
    double time = timer.stop();

    check(capacity == std::numeric_limits<std::size_t>::max(), "TreeDictionary::GetCapacity");
    return time;
}

double map_tree(const Input& input) {
    AVLTree<int> tree;
    fill(tree, input);
    const std::function<int(const int&)> increment = [](int key) { return key + 1; };
    Timer timer;
    timer.start();
    AVLTree<int> result = tree.map(increment);
    double time = timer.stop();

    for (const std::pair<int, int>& entry : input.entries) {
        check(result.contains(entry.first + 1), "AVLTree::map");
    }
    check(result.get_size() == input.entries.size(), "AVLTree::map");
    return time;
}

double where_tree(const Input& input) {
    AVLTree<int> tree;
    fill(tree, input);
    const std::function<bool(const int&)> matches = [](int key) { return key % 4 == 0; };
    Timer timer;
    timer.start();
    AVLTree<int> result = tree.where(matches);
    double time = timer.stop();

    for (const std::pair<int, int>& entry : input.entries) {
        check(result.contains(entry.first) == matches(entry.first), "AVLTree::where");
    }
    check(result.get_size() == (input.entries.size() + 1) / 2, "AVLTree::where");
    return time;
}

double reduce_tree(const Input& input) {
    AVLTree<int> tree;
    fill(tree, input);
    const std::function<std::int64_t(const int&, std::int64_t&)> add_key =
        [](int key, std::int64_t sum) { return sum + key; };
    Timer timer;
    timer.start();
    std::int64_t sum = tree.reduce<std::int64_t>(add_key, 0);
    double time = timer.stop();

    std::int64_t count = input.entries.size();
    check(sum == count * (count - 1), "AVLTree::reduce");
    return time;
}

Measurement summarize(const char* operation, const char* model, int count, std::size_t operations,
                      std::vector<double>& samples) {
    std::sort(samples.begin(), samples.end());
    return {operation, model, count, operations, samples[repeats / 2] / operations,
            samples.front() / operations, samples.back() / operations};
}

using Experiment = double (*)(const Input&);

void compare(std::vector<Measurement>& results, const char* operation, int count,
             std::size_t operations, Experiment dictionary, Experiment standard_map, const Input& input) {
    std::vector<double> dictionary_samples;
    std::vector<double> map_samples;
    dictionary(input);
    standard_map(input);
    for (int run = 0; run < repeats; ++run) {
        if (run % 2 == 0) {
            map_samples.push_back(standard_map(input));
            dictionary_samples.push_back(dictionary(input));
        } else {
            dictionary_samples.push_back(dictionary(input));
            map_samples.push_back(standard_map(input));
        }
    }
    results.push_back(summarize(operation, dictionary_model, count, operations, dictionary_samples));
    results.push_back(summarize(operation, map_model, count, operations, map_samples));
}

void measure(std::vector<Measurement>& results, const char* operation, const char* model, int count,
             std::size_t operations, Experiment experiment, const Input& input) {
    std::vector<double> samples;
    experiment(input);
    for (int run = 0; run < repeats; ++run) {
        samples.push_back(experiment(input));
    }
    results.push_back(summarize(operation, model, count, operations, samples));
}
}

std::vector<Measurement> run_benchmarks() {
    std::vector<Measurement> results;
    for (int point = 0; point < 25; ++point) {
        int count = std::lround(100 * std::pow(1000, point / 24.0));
        Input input = make_input(count);
        compare(results, "Вставка", count, input.entries.size(), add_dictionary, add_map, input);
        compare(results, "Проверка наличия — попадание", count, input.hits.size(),
                contains_dictionary_hits, contains_map_hits, input);
        compare(results, "Проверка наличия — промах", count, input.misses.size(),
                contains_dictionary_misses, contains_map_misses, input);
        compare(results, "Чтение по ключу", count, input.hits.size(), get_dictionary, get_map, input);
        compare(results, "Обновление", count, input.updates.size(), set_dictionary, set_map, input);
        compare(results, "Удаление", count, input.erase_order.size(), remove_dictionary, remove_map, input);
        compare(results, "Нижняя граница", count, input.bounds.size(), lower_dictionary, lower_map, input);
        compare(results, "Верхняя граница", count, input.bounds.size(), upper_dictionary, upper_map, input);
        compare(results, "Число записей", count, query_count, count_dictionary, count_map, input);
        measure(results, "Число записей", control_model, count, query_count, count_control, input);
        measure(results, "Вместимость через IDictionary", dictionary_model, count, query_count,
                capacity_dictionary, input);
        measure(results, "Преобразование map", avl_model, count, input.entries.size(), map_tree, input);
        measure(results, "Фильтрация where", avl_model, count, input.entries.size(), where_tree, input);
        measure(results, "Свёртка reduce", avl_model, count, input.entries.size(), reduce_tree, input);
    }
    return results;
}
