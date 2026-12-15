#pragma once

#include "tree_dictionary.h"

#include <memory>
#include <vector>

template <class Key, class Id> class Index {
  private:
    TreeDictionary<Key, std::shared_ptr<std::vector<Id>>> ids_by_key_;

  public:
    void Add(const Key& key, const Id& id) {
        if (ids_by_key_.ContainsKey(key)) {
            ids_by_key_.Get(key)->push_back(id);
        } else {
            ids_by_key_.Add(key, std::make_shared<std::vector<Id>>(1, id));
        }
    }

    std::vector<Id> FindExact(const Key& key) const {
        if (!ids_by_key_.ContainsKey(key)) {
            return {};
        }
        return *ids_by_key_.Get(key);
    }
};
