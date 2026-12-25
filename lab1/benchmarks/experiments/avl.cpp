#include "experiments.h"

namespace {
void fill(AVLTree<int> &tree, const Input &input) {
    for (int index = 0; index < input.count; ++index) {
        const auto &entry = input.entries[index];
        tree.insert(entry.key);
    }
}
} // namespace

double map_tree(const Input &input) {
    AVLTree<int> tree;
    fill(tree, input);
    const std::function<int(const int &)> increment = [](int key) { return key + 1; };
    Timer timer;
    timer.start();
    AVLTree<int> result = tree.map(increment);
    double time = timer.stop();

    for (int index = 0; index < input.count; ++index) {
        const auto &entry = input.entries[index];
        check(result.contains(entry.key + 1), "AVLTree::map");
    }
    check(result.get_size() == static_cast<std::size_t>(input.count), "AVLTree::map");
    return time;
}

double where_tree(const Input &input) {
    AVLTree<int> tree;
    fill(tree, input);
    const std::function<bool(const int &)> matches = [](int key) { return key % 4 == 0; };
    Timer timer;
    timer.start();
    AVLTree<int> result = tree.where(matches);
    double time = timer.stop();

    for (int index = 0; index < input.count; ++index) {
        const auto &entry = input.entries[index];
        check(result.contains(entry.key) == matches(entry.key), "AVLTree::where");
    }
    check(result.get_size() == (static_cast<std::size_t>(input.count) + 1) / 2, "AVLTree::where");
    return time;
}

double reduce_tree(const Input &input) {
    AVLTree<int> tree;
    fill(tree, input);
    const std::function<std::int64_t(const int &, std::int64_t &)> add_key =
        [](int key, std::int64_t sum) { return sum + key; };
    Timer timer;
    timer.start();
    std::int64_t sum = tree.reduce<std::int64_t>(add_key, 0);
    double time = timer.stop();

    std::int64_t count = static_cast<std::size_t>(input.count);
    check(sum == count * (count - 1), "AVLTree::reduce");
    return time;
}
