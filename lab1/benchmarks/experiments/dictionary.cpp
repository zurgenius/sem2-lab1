#include "experiments.h"
#include "tree_dictionary.h"

void observe(const TreeDictionary<int, int> &);
void observe(const int &);
const IDictionary<int, int> &dictionary_interface(const IDictionary<int, int> &);

void fill(TreeDictionary<int, int> &dictionary, const Input &input) {
    for (int index = 0; index < input.count; ++index) {
        const auto &entry = input.entries[index];
        dictionary.Add(entry.key, entry.value);
    }
}

double contains_dictionary(const Input &input, bool hits) {
    TreeDictionary<int, int> dictionary;
    fill(dictionary, input);
    const auto &queries = hits ? input.hits : input.misses;
    int found = 0;
    Timer timer;
    timer.start();
    for (int key : queries) {
        found += dictionary.ContainsKey(key);
    }
    double time = timer.stop();

    check(found == (hits ? query_count : 0), "TreeDictionary::ContainsKey");
    return time;
}

double add_dictionary(const Input &input) {
    TreeDictionary<int, int> dictionary;
    Timer timer;
    timer.start();
    for (int index = 0; index < input.count; ++index) {
        const auto &entry = input.entries[index];
        dictionary.Add(entry.key, entry.value);
    }
    double time = timer.stop();

    check(static_cast<int>(dictionary.GetCount()) == input.count, "TreeDictionary::Add");
    for (int index = 0; index < input.count; ++index) {
        const auto &entry = input.entries[index];
        check(dictionary.Get(entry.key) == entry.value, "TreeDictionary::Add");
    }
    return time;
}

double contains_dictionary_hits(const Input &input) { return contains_dictionary(input, true); }

double contains_dictionary_misses(const Input &input) { return contains_dictionary(input, false); }

double get_dictionary(const Input &input) {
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

double set_dictionary(const Input &input) {
    TreeDictionary<int, int> dictionary;
    fill(dictionary, input);
    Timer timer;
    timer.start();
    for (int index = 0; index < input.count; ++index) {
        const auto &entry = input.updates[index];
        dictionary.Set(entry.key, entry.value);
    }
    double time = timer.stop();

    check(static_cast<int>(dictionary.GetCount()) == input.count, "TreeDictionary::Set");
    for (int index = 0; index < input.count; ++index) {
        const auto &entry = input.updates[index];
        check(dictionary.Get(entry.key) == entry.value, "TreeDictionary::Set");
    }
    return time;
}

double remove_dictionary(const Input &input) {
    TreeDictionary<int, int> dictionary;
    fill(dictionary, input);
    Timer timer;
    timer.start();
    for (int index = 0; index < input.count; ++index) {
        int key = input.erase_order[index];
        dictionary.Remove(key);
    }
    double time = timer.stop();

    check(dictionary.GetCount() == 0, "TreeDictionary::Remove");
    return time;
}

double lower_dictionary(const Input &input) {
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

double upper_dictionary(const Input &input) {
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

double count_dictionary(const Input &input) {
    TreeDictionary<int, int> dictionary;
    fill(dictionary, input);
    int sum = 0;
    Timer timer;
    timer.start();
    for (int index = 0; index < query_count; ++index) {
        observe(dictionary);
        sum += static_cast<int>(dictionary.GetCount());
    }
    double time = timer.stop();

    check(sum == input.count * query_count, "TreeDictionary::GetCount");
    return time;
}

double count_control(const Input &input) {
    int count = input.count;
    int sum = 0;
    Timer timer;
    timer.start();
    for (int index = 0; index < query_count; ++index) {
        observe(count);
        sum += count;
    }
    double time = timer.stop();

    check(sum == input.count * query_count, "контрольный цикл");
    return time;
}

double capacity_dictionary(const Input &input) {
    TreeDictionary<int, int> dictionary;
    fill(dictionary, input);
    const IDictionary<int, int> &view = dictionary_interface(dictionary);
    decltype(view.GetCapacity()) capacity = 0;
    Timer timer;
    timer.start();
    for (int index = 0; index < query_count; ++index) {
        capacity = view.GetCapacity();
    }
    double time = timer.stop();

    check(capacity == std::numeric_limits<decltype(capacity)>::max(),
          "TreeDictionary::GetCapacity");
    return time;
}
