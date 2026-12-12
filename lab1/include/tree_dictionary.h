#pragma once

#include "binary_search_tree.h"
#include "idictionary.h"

#include <limits>
#include <stdexcept>

template <class K, class V> class TreeDictionary : public IDictionary<K, V> {
  private:
    BinarySearchTree<K, V> tree_;

  public:
    int GetCount() const override {
        return static_cast<int>(tree_.get_size());
    }

    int GetCapacity() const override {
        return std::numeric_limits<int>::max();
    }

    bool ContainsKey(const K& key) const override {
        return tree_.contains(key);
    }

    const V& Get(const K& key) const override {
        return tree_.find(key).value;
    }

    V& Get(const K& key) override {
        return tree_.find_value(key);
    }

    void Add(const K& key, const V& value) override {
        if (GetCount() == GetCapacity()) {
            throw std::overflow_error("Dictionary capacity exceeded");
        }
        if (!tree_.insert({key, value})) {
            throw std::invalid_argument("Key already exists");
        }
    }

    void Remove(const K& key) override {
        if (!tree_.delete_node(key)) {
            throw std::out_of_range("Key not found");
        }
    }
};
