#pragma once

#include "linked_list.h"

#include <concepts>
#include <cstddef>
#include <memory>
#include <type_traits>
#include <utility>

template <class K>
concept LessComparableKey = requires(const K& a, const K& b) {
    { a < b } -> std::convertible_to<bool>;
};

template <class K, class V = void>
    requires LessComparableKey<K>
class AVLTree {
  public:
    struct KeyValue {
        K key;
        V value;
    };

  private:
    using TreeEntry = std::conditional_t<std::is_void_v<V>, K, KeyValue>;

    struct Node {
        explicit Node(const TreeEntry& entry) : data(entry) {}

        TreeEntry data;
        std::unique_ptr<Node> left;
        std::unique_ptr<Node> right;
        int height = 1;
    };

    std::unique_ptr<Node> root_;
    std::size_t size_ = 0;

    const K& key_of(const TreeEntry& entry) const requires std::is_void_v<V>;
    const K& key_of(const TreeEntry& entry) const requires (!std::is_void_v<V>);
    Node* find_node(const K& key) const;
    Node& node_at(const K& key) const;

    // Хелперы для балансировки
    int height_of(const std::unique_ptr<Node>& node) const;
    void update_height(Node& node);
    int balance_factor(const Node& node) const;
    void rotate_left(std::unique_ptr<Node>& node);
    void rotate_right(std::unique_ptr<Node>& node);
    void rebalance(std::unique_ptr<Node>& node);
    void rebalance_path(LinkedList<std::unique_ptr<Node>*>& path);

  public:
    AVLTree() = default;

    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;

    AVLTree(AVLTree&& other)
        : root_(std::move(other.root_)),
          size_(std::exchange(other.size_, 0)) {}
    AVLTree& operator=(AVLTree&&) = delete;

    ~AVLTree();

    bool insert(const TreeEntry& entry);
    bool delete_node(const K& key);
    bool contains(const K& key) const;
    const TreeEntry& find(const K& key) const;

    // Первая запись с подходящим ключом. Если её нет, бросает std::out_of_range.
    // После первого подходящего ключа условие должно выполняться для всех следующих.
    template <class Predicate>
    const TreeEntry& find_first(Predicate predicate) const;

    auto& find_value(const K& key) requires (!std::is_void_v<V>);

    std::size_t get_size() const noexcept;
    int get_height() const noexcept;

    // Вызывает visit(запись, глубина) в порядке КЛП.
    template <class Visitor>
    void visit_preorder(Visitor visit) const;

    // Преобразует ключи и сохраняет тип K.
    template <class Mapper>
    AVLTree<K, V> map(Mapper mapper) const requires std::is_void_v<V>;

    // Сохраняет ключи. Тип результата функции становится типом значения.
    // Если функция вернула ссылку, объект должен оставаться живым при её использовании.
    template <class Mapper>
    auto map(Mapper mapper) const requires (!std::is_void_v<V>);

    template <class Reducer, class Accumulator>
    Accumulator reduce(Reducer reduce_value, Accumulator accumulator) const;

    template <class Predicate>
    AVLTree where(Predicate predicate) const;
};

#include "detail/avl_tree.tpp"
