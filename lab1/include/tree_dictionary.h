#pragma once

#include "avl_tree.h"
#include "idictionary.h"

#include <limits>
#include <stdexcept>

template <class K, class V> class TreeDictionary : public IDictionary<K, V> {
  private:
    AVLTree<K, V> tree_;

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

    const V& LowerBound(const K& key) const {
        return tree_.find_first([&key](const K& current_key) {
            return !(current_key < key);
        }).value;
    }

    const V& UpperBound(const K& key) const {
        return tree_.find_first([&key](const K& current_key) {
            return key < current_key;
        }).value;
    }

    void Set(const K& key, const V& value) override {
        tree_.find_value(key) = value;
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
