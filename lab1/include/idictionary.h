#pragma once

#include <cstddef>

template <class K, class V> class IDictionary {
  public:
    virtual ~IDictionary() = default;

    virtual std::size_t GetCount() const = 0;
    virtual std::size_t GetCapacity() const = 0;
    virtual bool ContainsKey(const K& key) const = 0;
    virtual const V& Get(const K& key) const = 0;
    virtual void Set(const K& key, const V& value) = 0;
    virtual void Add(const K& key, const V& value) = 0;
    virtual void Remove(const K& key) = 0;
};
