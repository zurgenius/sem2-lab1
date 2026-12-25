#include "experiments.h"
#include "tree_dictionary.h"

#include <map>

// Отдельная компиляция сохраняет вызовы внутри коротких замеров.
void observe(const TreeDictionary<int, int> &) {}
void observe(const std::map<int, int> &) {}
void observe(const std::size_t &) {}

const IDictionary<int, int> &dictionary_interface(const IDictionary<int, int> &dictionary) {
    return dictionary;
}
void check(bool matches, const std::string &operation) {
    if (!matches) {
        throw std::runtime_error("Неверный результат замера: " + operation);
    }
}
