#include "avl_tree.h"

#include <stdexcept>
#include <utility>

// Деструктор

template <class K, class V>
    requires LessComparableKey<K>
AVLTree<K, V>::~AVLTree() {
    while (root_) {
        std::shared_ptr<Node> node = std::move(root_);
        if (node->left) {
            // Правый поворот поднимает левого ребёнка к корню.
            std::shared_ptr<Node> left = std::move(node->left);
            node->left = std::move(left->right);
            left->right = std::move(node);
            root_ = std::move(left);
        } else {
            root_ = std::move(node->right);
        }
    }
}

// Основные операции дерева

namespace avl_detail {
inline void check_version(std::size_t expected, std::size_t actual) {
    if (actual != expected) {
        throw std::logic_error("Tree modified during traversal");
    }
}

inline void require_found(bool found) {
    if (!found) {
        throw std::out_of_range("Key not found");
    }
}
}

template <class K, class V>
    requires LessComparableKey<K>
bool AVLTree<K, V>::insert(const TreeEntry& entry) {
    bool inserted = false;
    root_ = insert_node(root_, entry, inserted);
    if (inserted) {
        ++size_;
        ++version_;
    }
    return inserted;
}

template <class K, class V>
    requires LessComparableKey<K>
std::shared_ptr<typename AVLTree<K, V>::Node> AVLTree<K, V>::insert_node(
    std::shared_ptr<Node> node, const TreeEntry& entry, bool& inserted) {
    if (!node) {
        inserted = true;
        return std::make_shared<Node>(entry);
    }

    const K& key = key_of(entry);
    const K& current_key = key_of(node->data);
    if (key < current_key) {
        node->left = insert_node(node->left, entry, inserted);
    } else if (current_key < key) {
        node->right = insert_node(node->right, entry, inserted);
    } else {
        return node;
    }
    return inserted ? rebalance(node) : node;
}

template <class K, class V>
    requires LessComparableKey<K>
bool AVLTree<K, V>::delete_node(const K& key) {
    bool removed = false;
    root_ = erase_node(root_, key, removed);
    if (removed) {
        --size_;
        ++version_;
    }
    return removed;
}

template <class K, class V>
    requires LessComparableKey<K>
std::shared_ptr<typename AVLTree<K, V>::Node> AVLTree<K, V>::erase_node(
    std::shared_ptr<Node> node, const K& key, bool& removed) {
    if (!node) {
        return nullptr;
    }

    const K& current_key = key_of(node->data);
    if (key < current_key) {
        node->left = erase_node(node->left, key, removed);
    } else if (current_key < key) {
        node->right = erase_node(node->right, key, removed);
    } else {
        removed = true;
        if (!node->left) return node->right;
        if (!node->right) return node->left;

        std::shared_ptr<Node> successor = node->right;
        while (successor->left) {
            successor = successor->left;
        }
        successor->right = erase_node(node->right, key_of(successor->data), removed);
        successor->left = node->left;
        node = successor;
    }
    return removed ? rebalance(node) : node;
}

template <class K, class V>
    requires LessComparableKey<K>
template <class N>
std::shared_ptr<N> AVLTree<K, V>::find_node(const K& key) const {
    std::shared_ptr<N> current = root_;
    while (current) {
        const K& current_key = key_of(current->data);
        if (key < current_key) {
            current = current->left;
        } else if (current_key < key) {
            current = current->right;
        } else {
            return current;
        }
    }
    return nullptr;
}

template <class K, class V>
    requires LessComparableKey<K>
const K& AVLTree<K, V>::key_of(const TreeEntry& entry) const requires std::is_void_v<V> {
    return entry;
}

template <class K, class V>
    requires LessComparableKey<K>
const K& AVLTree<K, V>::key_of(const TreeEntry& entry) const requires (!std::is_void_v<V>) {
    return entry.key;
}

template <class K, class V>
    requires LessComparableKey<K>
bool AVLTree<K, V>::contains(const K& key) const {
    return find_node<const Node>(key) != nullptr;
}

template <class K, class V>
    requires LessComparableKey<K>
const typename AVLTree<K, V>::TreeEntry& AVLTree<K, V>::find(const K& key) const {
    std::shared_ptr<const Node> node = find_node<const Node>(key);
    avl_detail::require_found(node != nullptr);
    return node->data;
}

template <class K, class V>
    requires LessComparableKey<K>
const typename AVLTree<K, V>::TreeEntry& AVLTree<K, V>::find_first(
    const std::function<bool(const K&)>& predicate) const {
    const std::size_t expected_version = version_;
    std::shared_ptr<const Node> current = root_;
    std::shared_ptr<const Node> candidate;

    while (current) {
        const bool matches = predicate(key_of(current->data));
        avl_detail::check_version(expected_version, version_);
        if (matches) {
            candidate = current;
            current = current->left;
        } else {
            current = current->right;
        }
    }
    avl_detail::require_found(candidate != nullptr);
    return candidate->data;
}

template <class K, class V>
    requires LessComparableKey<K>
auto& AVLTree<K, V>::find_value(const K& key) requires (!std::is_void_v<V>) {
    std::shared_ptr<Node> node = find_node<Node>(key);
    avl_detail::require_found(node != nullptr);
    return node->data.value;
}

template <class K, class V>
    requires LessComparableKey<K>
std::size_t AVLTree<K, V>::get_size() const noexcept {
    return size_;
}

template <class K, class V>
    requires LessComparableKey<K>
int AVLTree<K, V>::get_height() const noexcept {
    return root_ ? root_->height : 0;
}

template <class K, class V>
    requires LessComparableKey<K>
void AVLTree<K, V>::visit_preorder(const std::function<void(const TreeEntry&, int)>& visit) const {
    const std::size_t expected_version = version_;
    if (!root_) {
        return;
    }

    struct VisitNode {
        std::shared_ptr<const Node> node;
        int depth;
    };
    LinkedList<VisitNode> pending;
    pending.prepend({root_, 0});

    while (pending.get_length() > 0) {
        const VisitNode current = pending.get_first();
        pending.pop_front();

        visit(current.node->data, current.depth);
        avl_detail::check_version(expected_version, version_);
        if (current.node->right) {
            pending.prepend({current.node->right, current.depth + 1});
        }
        if (current.node->left) {
            pending.prepend({current.node->left, current.depth + 1});
        }
    }
}

// Функции высшего порядка

template <class K, class V>
    requires LessComparableKey<K>
AVLTree<K, V> AVLTree<K, V>::map(const std::function<K(const K&)>& mapper) const
    requires std::is_void_v<V> {
    AVLTree<K, V> result;
    visit_preorder([&result, &mapper](const K& key, int) { result.insert(mapper(key)); });
    return result;
}

template <class K, class V>
    requires LessComparableKey<K>
template <class Result>
AVLTree<K, Result> AVLTree<K, V>::map(const std::function<Result(const MapInput&)>& mapper) const
    requires (!std::is_void_v<V> && !std::is_void_v<Result>) {
    AVLTree<K, Result> result;
    visit_preorder([&result, &mapper](const TreeEntry& entry, int) {
        result.insert({entry.key, mapper(entry.value)});
    });
    return result;
}

template <class K, class V>
    requires LessComparableKey<K>
AVLTree<K, V> AVLTree<K, V>::where(const std::function<bool(const TreeEntry&)>& predicate) const {
    AVLTree result;
    visit_preorder([&result, &predicate](const TreeEntry& entry, int) {
        if (predicate(entry)) {
            result.insert(entry);
        }
    });
    return result;
}

template <class K, class V>
    requires LessComparableKey<K>
template <class Accumulator>
Accumulator AVLTree<K, V>::reduce(
    const std::function<Accumulator(const TreeEntry&, Accumulator&)>& reduce_value,
    Accumulator accumulator) const {
    visit_preorder([&accumulator, &reduce_value](const TreeEntry& entry, int) {
        accumulator = reduce_value(entry, accumulator);
    });
    return accumulator;
}

// Хелперы для балансировки

template <class K, class V>
    requires LessComparableKey<K>
std::shared_ptr<typename AVLTree<K, V>::Node> AVLTree<K, V>::rotate_left(
    std::shared_ptr<Node> node) {
    std::shared_ptr<Node> right = node->right;
    node->right = right->left;
    right->left = node;
    node->height = node->child_heights().height();
    right->height = right->child_heights().height();
    return right;
}

template <class K, class V>
    requires LessComparableKey<K>
std::shared_ptr<typename AVLTree<K, V>::Node> AVLTree<K, V>::rotate_right(
    std::shared_ptr<Node> node) {
    std::shared_ptr<Node> left = node->left;
    node->left = left->right;
    left->right = node;
    node->height = node->child_heights().height();
    left->height = left->child_heights().height();
    return left;
}

template <class K, class V>
    requires LessComparableKey<K>
std::shared_ptr<typename AVLTree<K, V>::Node> AVLTree<K, V>::rebalance(
    std::shared_ptr<Node> node) {
    const ChildHeights heights = node->child_heights();
    node->height = heights.height();
    const int balance = heights.balance();
    if (balance > 1) {
        if (node->left->child_heights().balance() < 0) {
            node->left = rotate_left(node->left);
        }
        return rotate_right(node);
    }
    if (balance < -1) {
        if (node->right->child_heights().balance() > 0) {
            node->right = rotate_right(node->right);
        }
        return rotate_left(node);
    }
    return node;
}
