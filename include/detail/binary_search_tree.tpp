#include "binary_search_tree.h"
#include "linked_list.h"

#include <charconv>
#include <functional>
#include <stdexcept>
#include <system_error>
#include <utility>

template <class K, class V>
BinarySearchTree<K, V>::~BinarySearchTree() {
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

template <class K, class V>
const K& BinarySearchTree<K, V>::key_of(const Entry& entry) {
    if constexpr (std::is_void_v<V>) {
        return entry;
    } else {
        return entry.key;
    }
}

template <class K, class V>
bool BinarySearchTree<K, V>::insert(const Entry& entry) {
    if (!root_) {
        root_ = std::make_unique<Node>(entry);
        ++size_;
        return true;
    }

    const K& key = key_of(entry);
    Node* current = root_.get();

    while (true) {
        const K& current_key = key_of(current->data);
        const bool go_left = key < current_key;
        if (!go_left && !(current_key < key)) {
            return false;
        }

        auto& child = go_left ? current->left : current->right;
        if (!child) {
            child = std::make_unique<Node>(entry);
            ++size_;
            return true;
        }

        current = child.get();
    }
}

template <class K, class V>
typename BinarySearchTree<K, V>::Node* BinarySearchTree<K, V>::find_node(const K& key) const {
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
typename BinarySearchTree<K, V>::Node& BinarySearchTree<K, V>::node_at(const K& key) const {
    auto* node = find_node(key);
    if (!node) {
        throw std::out_of_range("Key not found");
    }
    return *node;
}

template <class K, class V>
bool BinarySearchTree<K, V>::contains(const K& key) const {
    return find_node(key) != nullptr;
}

template <class K, class V>
const TreeEntry<K, V>& BinarySearchTree<K, V>::find(const K& key) const {
    return node_at(key).data;
} 

template <class K, class V>
template <class Mapped>
std::enable_if_t<!std::is_void_v<Mapped> && std::is_same_v<Mapped, V>, Mapped>&
BinarySearchTree<K, V>::find_value(const K& key) {
    return node_at(key).data.value;
}

template <class K, class V>
bool BinarySearchTree<K, V>::erase(const K& key) {
    Node* parent = nullptr;
    Node* tmp = root_.get();

    // 1. доходим до искомого узла
    while (tmp) {
        const K& current_key = key_of(tmp->data);
        if (key < current_key) {
            parent = tmp;
            tmp = tmp->left.get();
        } else if (current_key < key) {
            parent = tmp;
            tmp = tmp->right.get();
        } else {
            break;
        }
    }

    if (!tmp) {
        return false;
    }


    const bool is_left_child = parent && parent->left.get() == tmp;
    auto& owner = parent ? (is_left_child ? parent->left : parent->right) : root_;
    auto removed = std::move(owner);

    // 2. на место удаленного узла переставляем детей (в худш. случае самого левого ребенка правого поддерева)
    if (!removed->left) {
        owner = std::move(removed->right);
    } else if (!removed->right) {
        owner = std::move(removed->left);
    } else {
        Node* successor_parent = removed.get();
        Node* successor_node = removed->right.get();

        while (successor_node->left) {
            successor_parent = successor_node;
            successor_node = successor_node->left.get();
        }

        auto& successor_owner = successor_parent == removed.get()
            ? removed->right
            : successor_parent->left;

        auto successor = std::move(successor_owner);
        successor_owner = std::move(successor->right);
        successor->left = std::move(removed->left);
        successor->right = std::move(removed->right);
        owner = std::move(successor);
    }

    --size_;
    return true;
}

template <class K, class V>
std::size_t BinarySearchTree<K, V>::get_size() const noexcept {
    return size_;
}

template <class K, class V>
template <class Visitor>
void BinarySearchTree<K, V>::visit_preorder(Visitor visit, bool include_empty) const {
    if (!root_ && !include_empty) {
        return;
    }

    LinkedList<const Node*> pending;
    pending.prepend(root_.get());

    while (pending.get_length() > 0) {
        const Node* node = pending.get_first();
        pending.pop_front();

        visit(node);
        if (!node) {
            continue;
        }
        if (include_empty || node->right) {
            pending.prepend(node->right.get());
        }
        if (include_empty || node->left) {
            pending.prepend(node->left.get());
        }
    }
}

template <class K, class V>
template <class Reducer, class Accumulator>
Accumulator BinarySearchTree<K, V>::reduce(Reducer reduce_value, Accumulator accumulator) const {
    visit_preorder([&](const Node* node) {
        accumulator = reduce_value(node->data, accumulator);
    });
    return accumulator;
}

template <class K, class V>
template <class Predicate>
BinarySearchTree<K, V> BinarySearchTree<K, V>::where(Predicate predicate) const {
    BinarySearchTree result;
    visit_preorder([&](const Node* node) {
        if (predicate(node->data)) {
            result.insert(node->data);
        }
    });
    return result;
}

template <class K, class V>
template <class Mapper>
BinarySearchTree<K, V> BinarySearchTree<K, V>::map(Mapper mapper) const {
    BinarySearchTree result;
    visit_preorder([&](const Node* node) { result.insert(mapper(node->data)); });
    return result;
}

template <class K, class V>
template <class Encoder>
std::string BinarySearchTree<K, V>::to_string(Encoder encode) const {
    std::string result;
    visit_preorder(
        [&](const Node* node) {
            if (!node) {
                result += '#';
                return;
            }
            const std::string value(encode(node->data));
            result += std::to_string(value.size());
            result += ':';
            result += value;
        },
        true);
    return result;
}

template <class K, class V>
template <class Decoder>
BinarySearchTree<K, V> BinarySearchTree<K, V>::from_string(std::string_view input, Decoder decode) {
    const auto read_node = [&]() -> std::unique_ptr<Node> {
        if (input.empty()) {
            throw std::invalid_argument("Incomplete tree");
        }
        if (input.front() == '#') {
            input.remove_prefix(1);
            return nullptr;
        }

        std::size_t length = 0;
        const char* end = input.data() + input.size();
        const auto [separator, error] = std::from_chars(input.data(), end, length);
        if (error != std::errc{} || separator == end || *separator != ':') {
            throw std::invalid_argument("Invalid value length");
        }

        input.remove_prefix(static_cast<std::size_t>(separator - input.data()) + 1);
        if (length > input.size()) {
            throw std::invalid_argument("Invalid value length");
        }
        const auto payload = input.substr(0, length);
        input.remove_prefix(length);
        return std::make_unique<Node>(decode(payload));
    };

    BinarySearchTree result;
    LinkedList<std::reference_wrapper<std::unique_ptr<Node>>> pending;
    pending.prepend(std::ref(result.root_));

    while (pending.get_length() > 0) {
        auto& destination = pending.get_first().get();
        pending.pop_front();
        destination = read_node();
        if (destination) {
            ++result.size_;
            pending.prepend(std::ref(destination->right));
            pending.prepend(std::ref(destination->left));
        }
    }

    if (!input.empty()) {
        throw std::invalid_argument("Unexpected data after the tree");
    }

    LinkedList<const Node*> ancestors;
    const Node* current = result.root_.get();
    const Node* previous = nullptr;
    while (current || ancestors.get_length() > 0) {
        while (current) {
            ancestors.prepend(current);
            current = current->left.get();
        }
        current = ancestors.get_first();
        ancestors.pop_front();
        if (previous && !(key_of(previous->data) < key_of(current->data))) {
            throw std::invalid_argument("Tree keys are not strictly ordered");
        }
        previous = current;
        current = current->right.get();
    }
    return result;
}
