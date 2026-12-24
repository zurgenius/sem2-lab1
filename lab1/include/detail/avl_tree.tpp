#include "avl_tree.h"

#include <stdexcept>
#include <utility>

// Деструктор

template <class K, class V>
    requires LessComparableKey<K>
AVLTree<K, V>::~AVLTree() {
    while (root_) {
        auto node = std::move(root_);
        if (node->left) {
            // Правый поворот поднимает левого ребёнка к корню.
            auto left = std::move(node->left);
            node->left = std::move(left->right);
            left->right = std::move(node);
            root_ = std::move(left);
        } else {
            root_ = std::move(node->right);
        }
    }
}

// Основные операции дерева

template <class K, class V>
    requires LessComparableKey<K>
bool AVLTree<K, V>::insert(const TreeEntry& entry) {
    LinkedList<std::unique_ptr<Node>*> path;
    auto* link = &root_;
    const K& key = key_of(entry);

    while (*link) {
        const K& current_key = key_of((*link)->data);
        const bool go_left = key < current_key;
        if (!go_left && !(current_key < key)) {
            return false;
        }
        path.prepend(link);
        link = go_left ? &(*link)->left : &(*link)->right;
    }

    *link = std::make_unique<Node>(entry);
    rebalance_path(path);
    ++size_;
    return true;
}

template <class K, class V>
    requires LessComparableKey<K>
bool AVLTree<K, V>::delete_node(const K& key) {
    LinkedList<std::unique_ptr<Node>*> path;
    auto* link = &root_;

    while (*link) {
        const K& current_key = key_of((*link)->data);
        const bool go_left = key < current_key;
        if (!go_left && !(current_key < key)) {
            break;
        }
        path.prepend(link);
        link = go_left ? &(*link)->left : &(*link)->right;
    }
    if (!*link) {
        return false;
    }

    if ((*link)->left && (*link)->right) {
        LinkedList<std::unique_ptr<Node>*> successor_path;
        auto* successor_link = &(*link)->right;
        while ((*successor_link)->left) {
            successor_path.prepend(successor_link);
            successor_link = &(*successor_link)->left;
        }

        auto successor = std::move(*successor_link);
        *successor_link = std::move(successor->right);
        // Сначала восстанавливаем баланс там, откуда забрали преемника.
        rebalance_path(successor_path);

        auto removed = std::move(*link);
        successor->left = std::move(removed->left);
        successor->right = std::move(removed->right);
        *link = std::move(successor);
        rebalance(*link);
    } else {
        auto removed = std::move(*link);
        *link = removed->left ? std::move(removed->left) : std::move(removed->right);
    }

    rebalance_path(path);
    --size_;
    return true;
}

template <class K, class V>
    requires LessComparableKey<K>
typename AVLTree<K, V>::Node* AVLTree<K, V>::find_node(const K& key) const {
    Node* current = root_.get();

    while (current) {
        const K& current_key = key_of(current->data);
        if (key < current_key) {
            current = current->left.get();
        } else if (current_key < key) {
            current = current->right.get();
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
typename AVLTree<K, V>::Node& AVLTree<K, V>::node_at(const K& key) const {
    auto* node = find_node(key);
    if (!node) {
        throw std::out_of_range("Key not found");
    }
    return *node;
}

template <class K, class V>
    requires LessComparableKey<K>
bool AVLTree<K, V>::contains(const K& key) const {
    return find_node(key) != nullptr;
}

template <class K, class V>
    requires LessComparableKey<K>
const typename AVLTree<K, V>::TreeEntry& AVLTree<K, V>::find(const K& key) const {
    return node_at(key).data;
}

template <class K, class V>
    requires LessComparableKey<K>
const typename AVLTree<K, V>::TreeEntry& AVLTree<K, V>::find_first(
    const std::function<bool(const K&)>& predicate) const {
    const Node* current = root_.get();
    const Node* candidate = nullptr;

    while (current) {
        if (predicate(key_of(current->data))) {
            candidate = current;
            current = current->left.get();
        } else {
            current = current->right.get();
        }
    }
    if (!candidate) {
        throw std::out_of_range("Key not found");
    }
    return candidate->data;
}

template <class K, class V>
    requires LessComparableKey<K>
auto& AVLTree<K, V>::find_value(const K& key) requires (!std::is_void_v<V>) {
    return node_at(key).data.value;
}

template <class K, class V>
    requires LessComparableKey<K>
std::size_t AVLTree<K, V>::get_size() const noexcept {
    return size_;
}

template <class K, class V>
    requires LessComparableKey<K>
int AVLTree<K, V>::get_height() const noexcept {
    return height_of(root_);
}

template <class K, class V>
    requires LessComparableKey<K>
void AVLTree<K, V>::visit_preorder(const std::function<void(const TreeEntry&, int)>& visit) const {
    if (!root_) {
        return;
    }

    struct VisitNode {
        const Node* node;
        int depth;
    };
    LinkedList<VisitNode> pending;
    pending.prepend({root_.get(), 0});

    while (pending.get_length() > 0) {
        const auto current = pending.get_first();
        pending.pop_front();

        visit(current.node->data, current.depth);
        if (current.node->right) {
            pending.prepend({current.node->right.get(), current.depth + 1});
        }
        if (current.node->left) {
            pending.prepend({current.node->left.get(), current.depth + 1});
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
int AVLTree<K, V>::height_of(const std::unique_ptr<Node>& node) const {
    return node ? node->height : 0;
}

template <class K, class V>
    requires LessComparableKey<K>
void AVLTree<K, V>::update_height(Node& node) {
    const int left_height = height_of(node.left);
    const int right_height = height_of(node.right);
    node.height = 1 + (left_height > right_height ? left_height : right_height);
}

template <class K, class V>
    requires LessComparableKey<K>
int AVLTree<K, V>::balance_factor(const Node& node) const {
    return height_of(node.left) - height_of(node.right);
}

template <class K, class V>
    requires LessComparableKey<K>
void AVLTree<K, V>::rotate_left(std::unique_ptr<Node>& node) {
    auto right = std::move(node->right);
    node->right = std::move(right->left);
    update_height(*node);
    right->left = std::move(node);
    update_height(*right);
    node = std::move(right);
}

template <class K, class V>
    requires LessComparableKey<K>
void AVLTree<K, V>::rotate_right(std::unique_ptr<Node>& node) {
    auto left = std::move(node->left);
    node->left = std::move(left->right);
    update_height(*node);
    left->right = std::move(node);
    update_height(*left);
    node = std::move(left);
}

template <class K, class V>
    requires LessComparableKey<K>
void AVLTree<K, V>::rebalance(std::unique_ptr<Node>& node) {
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

template <class K, class V>
    requires LessComparableKey<K>
void AVLTree<K, V>::rebalance_path(LinkedList<std::unique_ptr<Node>*>& path) {
    while (path.get_length() > 0) {
        auto* link = path.get_first();
        path.pop_front();
        rebalance(*link);
    }
}
