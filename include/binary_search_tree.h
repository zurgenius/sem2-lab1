#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>

template <class K, class V> struct KeyValue {
    K key;
    V value;
};

template <class K, class V>
using TreeEntry = std::conditional_t<std::is_void_v<V>, K, KeyValue<K, V>>;

template <class K, class V = void> class BinarySearchTree {
  public:
    using Entry = TreeEntry<K, V>;

  private:
    struct Node {
        explicit Node(const Entry& entry) : data(entry) {}

        Entry data;
        std::unique_ptr<Node> left;
        std::unique_ptr<Node> right;
    };

    std::unique_ptr<Node> root_;
    std::size_t size_ = 0;

    static const K& key_of(const Entry& entry);
    Node* find_node(const K& key) const;
    Node& node_at(const K& key) const;

    template <class Visitor>
    void visit_preorder(Visitor visit, bool include_empty = false) const;

  public:
    BinarySearchTree() = default;

    BinarySearchTree(const BinarySearchTree&) = delete;
    BinarySearchTree& operator=(const BinarySearchTree&) = delete;

    BinarySearchTree(BinarySearchTree&& other)
        : root_(std::move(other.root_)),
          size_(std::exchange(other.size_, 0)) {}
    BinarySearchTree& operator=(BinarySearchTree&&) = delete;

    ~BinarySearchTree();

    bool insert(const Entry& entry);
    bool contains(const K& key) const;
    bool erase(const K& key);
    const Entry& find(const K& key) const;

    template <class Mapped = V>
    std::enable_if_t<!std::is_void_v<Mapped> && std::is_same_v<Mapped, V>, Mapped>&
    find_value(const K& key);

    std::size_t get_size() const noexcept;

    template <class Reducer, class Accumulator>
    Accumulator reduce(Reducer reduce_value, Accumulator accumulator) const;

    template <class Predicate>
    BinarySearchTree where(Predicate predicate) const;

    template <class Mapper>
    BinarySearchTree map(Mapper mapper) const;

    template <class Encoder>
    std::string to_string(Encoder encode) const;

    template <class Decoder>
    static BinarySearchTree from_string(std::string_view input, Decoder decode);
};

#include "detail/binary_search_tree.tpp"
