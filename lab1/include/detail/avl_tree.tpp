#include "avl_tree.h"

#include <stdexcept>
#include <utility>

// Деструктор

template <class K, class V>
    requires LessComparableKey<K>
AVLTree<K, V>::~AVLTree() {
    while (root_) {
        if (root_->left) {
            rotate_right(root_);
        } else {
            root_ = root_->right;
        }
    }
}

// Основные операции дерева

template <class K, class V>
    requires LessComparableKey<K>
bool AVLTree<K, V>::insert(const TreeEntry& entry) {
    if (!insert_node(root_, entry)) return false;
    ++size_;
    return true;
}

template <class K, class V>
    requires LessComparableKey<K>
bool AVLTree<K, V>::insert_node(std::shared_ptr<Node>& node, const TreeEntry& entry) {
    if (!node) {
        node = std::make_shared<Node>(entry);
        return true;
    }

    const K& key = key_of(entry);
    const K& current_key = key_of(node->data);
    if (key < current_key) {
        if (!insert_node(node->left, entry)) return false;
    } else if (current_key < key) {
        if (!insert_node(node->right, entry)) return false;
    } else {
        return false;
    }

    rebalance(node);
    return true;
}

template <class K, class V>
    requires LessComparableKey<K>
bool AVLTree<K, V>::delete_node(const K& key) {
    if (!erase_node(root_, key)) return false;
    --size_;
    return true;
}

template <class K, class V>
    requires LessComparableKey<K>
bool AVLTree<K, V>::erase_node(std::shared_ptr<Node>& node, const K& key) {
    if (!node) return false;

    const K& current_key = key_of(node->data);
    if (key < current_key) {
        if (!erase_node(node->left, key)) return false;
    } else if (current_key < key) {
        if (!erase_node(node->right, key)) return false;
    } else if (!node->left || !node->right) {
        node = node->left ? node->left : node->right;
        return true;
    } else {
        std::shared_ptr<Node> successor = detach_min(node->right);
        successor->left = node->left;
        successor->right = node->right;
        node = std::move(successor);
    }

    rebalance(node);
    return true;
}

template <class K, class V>
    requires LessComparableKey<K>
std::shared_ptr<typename AVLTree<K, V>::Node> AVLTree<K, V>::detach_min(
    std::shared_ptr<Node>& node) {
    if (!node->left) {
        std::shared_ptr<Node> minimum = node;
        node = minimum->right;
        return minimum;
    }
    std::shared_ptr<Node> minimum = detach_min(node->left);
    rebalance(node);
    return minimum;
}

template <class K, class V>
    requires LessComparableKey<K>
std::shared_ptr<typename AVLTree<K, V>::Node> AVLTree<K, V>::find_node(const K& key) const {
    std::shared_ptr<Node> current = root_;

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
    return find_node(key) != nullptr;
}

template <class K, class V>
    requires LessComparableKey<K>
const typename AVLTree<K, V>::TreeEntry& AVLTree<K, V>::find(const K& key) const {
    std::shared_ptr<const Node> node = find_node(key);
    if (!node) throw std::out_of_range("Key not found");
    return node->data;
}

template <class K, class V>
    requires LessComparableKey<K>
const typename AVLTree<K, V>::TreeEntry& AVLTree<K, V>::find_first(
    const std::function<bool(const K&)>& predicate) const {
    std::shared_ptr<const Node> current = root_;
    std::shared_ptr<const Node> candidate;

    while (current) {
        if (predicate(key_of(current->data))) {
            candidate = current;
            current = current->left;
        } else {
            current = current->right;
        }
    }
    if (!candidate) {
        throw std::out_of_range("Key not found");
    }
    return find(key_of(candidate->data));
}

template <class K, class V>
    requires LessComparableKey<K>
auto& AVLTree<K, V>::find_value(const K& key) requires (!std::is_void_v<V>) {
    std::shared_ptr<Node> node = find_node(key);
    if (!node) throw std::out_of_range("Key not found");
    return node->data.value;
}

template <class K, class V>
    requires LessComparableKey<K>
std::size_t AVLTree<K, V>::get_size() const {
    return size_;
}

template <class K, class V>
    requires LessComparableKey<K>
int AVLTree<K, V>::get_height() const {
    return height_of(root_);
}

template <class K, class V>
    requires LessComparableKey<K>
void AVLTree<K, V>::visit_preorder(const std::function<void(const TreeEntry&, int)>& visit) const {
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
AVLTree<K, Result> AVLTree<K, V>::map(
    const std::function<Result(const std::conditional_t<std::is_void_v<V>, K, V>&)>& mapper) const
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
int AVLTree<K, V>::height_of(const std::shared_ptr<Node>& node) const {
    return node ? node->height : 0;
}

template <class K, class V>
    requires LessComparableKey<K>
void AVLTree<K, V>::update_height(Node& node) {
    const int left_height = height_of(node.left);
    const int right_height = height_of(node.right);
    node.height = 1 + std::max(left_height, right_height);
}

template <class K, class V>
    requires LessComparableKey<K>
int AVLTree<K, V>::balance_factor(const Node& node) const {
    return height_of(node.left) - height_of(node.right);
}

template <class K, class V>
    requires LessComparableKey<K>
void AVLTree<K, V>::rotate_left(std::shared_ptr<Node>& node) {
    std::shared_ptr<Node> right = std::move(node->right);
    node->right = std::move(right->left);
    update_height(*node);
    right->left = std::move(node);
    update_height(*right);
    node = std::move(right);
}

template <class K, class V>
    requires LessComparableKey<K>
void AVLTree<K, V>::rotate_right(std::shared_ptr<Node>& node) {
    std::shared_ptr<Node> left = std::move(node->left);
    node->left = std::move(left->right);
    update_height(*node);
    left->right = std::move(node);
    update_height(*left);
    node = std::move(left);
}

template <class K, class V>
    requires LessComparableKey<K>
void AVLTree<K, V>::rebalance(std::shared_ptr<Node>& node) {
    update_height(*node);
    const int balance = balance_factor(*node);
    if (balance > 1) {
        if (balance_factor(*node->left) < 0) {
            rotate_left(node->left);
        }
        rotate_right(node);
    } else if (balance < -1) {
        if (balance_factor(*node->right) > 0) {
            rotate_right(node->right);
        }
        rotate_left(node);
    }
}
