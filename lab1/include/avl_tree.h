#pragma once

#include "linked_list.h"

#include <algorithm>
#include <concepts>
#include <cstddef>
#include <functional>
#include <memory>
#include <type_traits>
#include <utility>

template <class K>
concept LessComparableKey = !std::is_reference_v<K> &&
    requires(const K& a, const K& b) {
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
    using MapInput = std::conditional_t<std::is_void_v<V>, K, V>;

    struct ChildHeights {
        int left;
        int right;

        int height() const noexcept { return 1 + std::max(left, right); }
        int balance() const noexcept { return left - right; }
    };

    struct Node {
        explicit Node(const TreeEntry& entry) : data(entry) {}

        TreeEntry data;
        std::shared_ptr<Node> left;
        std::shared_ptr<Node> right;
        int height = 1;

        ChildHeights child_heights() const noexcept {
            return {left ? left->height : 0, right ? right->height : 0};
        }
    };

    std::shared_ptr<Node> root_;
    std::size_t size_ = 0;
    std::size_t version_ = 0;

    std::shared_ptr<Node> insert_node(std::shared_ptr<Node> node, const TreeEntry& entry,
                                      bool& inserted);
    std::shared_ptr<Node> erase_node(std::shared_ptr<Node> node, const K& key, bool& removed);

    const K& key_of(const TreeEntry& entry) const requires std::is_void_v<V>;
    const K& key_of(const TreeEntry& entry) const requires (!std::is_void_v<V>);

    template <class N>
    std::shared_ptr<N> find_node(const K& key) const;

    // Хелперы для балансировки
    std::shared_ptr<Node> rotate_left(std::shared_ptr<Node> node);
    std::shared_ptr<Node> rotate_right(std::shared_ptr<Node> node);
    std::shared_ptr<Node> rebalance(std::shared_ptr<Node> node);

  public:
    AVLTree() = default;

    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;

    AVLTree(AVLTree&& other) noexcept
        : root_(std::move(other.root_)), size_(std::exchange(other.size_, 0)) {
        ++other.version_;
    }
    AVLTree& operator=(AVLTree&&) = delete;

    ~AVLTree();

    bool insert(const TreeEntry& entry);
    bool delete_node(const K& key);
    bool contains(const K& key) const;
    const TreeEntry& find(const K& key) const;

    // Первая запись с подходящим ключом. Если её нет, бросает std::out_of_range.
    // После первого подходящего ключа условие должно выполняться для всех следующих.
    const TreeEntry& find_first(const std::function<bool(const K&)>& predicate) const;

    auto& find_value(const K& key) requires (!std::is_void_v<V>);

    std::size_t get_size() const noexcept;
    int get_height() const noexcept;

    // Вызывает visit(запись, глубина) в порядке КЛП.
    void visit_preorder(const std::function<void(const TreeEntry&, int)>& visit) const;

    // Преобразует ключи и сохраняет тип K.
    AVLTree<K, V> map(const std::function<K(const K&)>& mapper) const requires std::is_void_v<V>;

    // Сохраняет ключи. Result задаёт тип значения в новом дереве.
    // Для ссылочного Result функция должна возвращать ссылку на объект,
    // который остаётся живым, пока им пользуются через новое дерево.
    template <class Result>
    AVLTree<K, Result> map(const std::function<Result(const MapInput&)>& mapper) const
        requires (!std::is_void_v<V> && !std::is_void_v<Result>);

    template <class Accumulator>
    Accumulator reduce(const std::function<Accumulator(const TreeEntry&, Accumulator&)>& reduce_value,
                       Accumulator accumulator) const;

    AVLTree where(const std::function<bool(const TreeEntry&)>& predicate) const;
};

#include "detail/avl_tree.tpp"
