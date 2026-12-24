#include "avl_tree.h"

#include <gtest/gtest.h>

#include <memory>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

using IntTree = AVLTree<int, int>;

static_assert(std::is_same_v<decltype(std::declval<const IntTree&>().find(1)),
                             const IntTree::KeyValue&>);
static_assert(std::is_same_v<decltype(std::declval<IntTree&>().find_value(1)), int&>);

TEST(AVLTreeBasicFunctions, InsertIntoEmptyTree) {
    //prepare
    AVLTree<int> tree;

    //act
    const bool inserted = tree.insert(8);

    //assert
    EXPECT_TRUE(inserted);
    EXPECT_TRUE(tree.contains(8));
}

TEST(AVLTreeBasicFunctions, InsertAddsLeftChild) {
    //prepare
    AVLTree<int> tree;
    tree.insert(8);

    //act
    const bool inserted = tree.insert(3);

    //assert
    EXPECT_TRUE(inserted);
    EXPECT_TRUE(tree.contains(3));
}

TEST(AVLTreeBasicFunctions, InsertAddsRightChild) {
    //prepare
    AVLTree<int> tree;
    tree.insert(8);

    //act
    const bool inserted = tree.insert(12);

    //assert
    EXPECT_TRUE(inserted);
    EXPECT_TRUE(tree.contains(12));
}

TEST(AVLTreeBasicFunctions, InsertRejectsDuplicateRoot) {
    //prepare
    AVLTree<int> tree;
    tree.insert(8);

    //act
    const bool inserted = tree.insert(8);

    //assert
    EXPECT_FALSE(inserted);
    EXPECT_EQ(tree.get_size(), 1U);
}

TEST(AVLTreeBasicFunctions, InsertRejectsDuplicateDescendant) {
    //prepare
    AVLTree<int> tree;
    for (int key : {8, 4, 12, 6}) tree.insert(key);

    //act
    const bool inserted = tree.insert(6);

    //assert
    EXPECT_FALSE(inserted);
    EXPECT_EQ(tree.get_size(), 4U);
}

TEST(AVLTreeBasicFunctions, InsertAcceptsValueWithoutOrdering) {
    //prepare
    AVLTree<int, std::weak_ptr<int>> tree;
    const auto value = std::make_shared<int>(42);
    tree.insert({5, value});

    //act
    const bool inserted = tree.insert({2, value});

    //assert
    EXPECT_TRUE(inserted);
    EXPECT_FALSE(tree.find(2).value.expired());
}

TEST(AVLTreeBasicFunctions, InsertLeavesOriginalDictionaryValueOnDuplicate) {
    //prepare
    AVLTree<int, std::string> tree;
    tree.insert({42, "Анна"});

    //act
    const bool inserted = tree.insert({42, "Борис"});

    //assert
    EXPECT_FALSE(inserted);
    EXPECT_EQ(tree.find(42).value, "Анна");
}

TEST(AVLTreeBasicFunctions, DeleteNodeReturnsFalseForEmptyTree) {
    //prepare
    AVLTree<int> tree;

    //act
    const bool deleted = tree.delete_node(8);

    //assert
    EXPECT_FALSE(deleted);
}

TEST(AVLTreeBasicFunctions, DeleteNodeReturnsFalseForMissingKey) {
    //prepare
    AVLTree<int> tree;
    for (int key : {8, 3, 12}) tree.insert(key);

    //act
    const bool deleted = tree.delete_node(5);

    //assert
    EXPECT_FALSE(deleted);
    EXPECT_EQ(tree.get_size(), 3U);
    EXPECT_TRUE(tree.contains(3));
}

TEST(AVLTreeBasicFunctions, DeleteNodeRemovesOnlyNode) {
    //prepare
    AVLTree<int> tree;
    tree.insert(8);

    //act
    const bool deleted = tree.delete_node(8);

    //assert
    EXPECT_TRUE(deleted);
    EXPECT_EQ(tree.get_size(), 0U);
}

TEST(AVLTreeBasicFunctions, DeleteNodeRemovesLeaf) {
    //prepare
    AVLTree<int> tree;
    for (int key : {8, 3, 12}) tree.insert(key);

    //act
    const bool deleted = tree.delete_node(3);

    //assert
    EXPECT_TRUE(deleted);
    EXPECT_FALSE(tree.contains(3));
    EXPECT_TRUE(tree.contains(8));
    EXPECT_TRUE(tree.contains(12));
}

TEST(AVLTreeBasicFunctions, DeleteNodePromotesOnlyLeftChildOfRoot) {
    //prepare
    AVLTree<int> tree;
    tree.insert(8);
    tree.insert(3);

    //act
    const bool deleted = tree.delete_node(8);

    //assert
    EXPECT_TRUE(deleted);
    EXPECT_EQ(tree.get_size(), 1U);
    EXPECT_TRUE(tree.contains(3));
    EXPECT_FALSE(tree.contains(8));
}

TEST(AVLTreeBasicFunctions, DeleteNodePromotesOnlyRightChildOfRoot) {
    //prepare
    AVLTree<int> tree;
    tree.insert(8);
    tree.insert(12);

    //act
    const bool deleted = tree.delete_node(8);

    //assert
    EXPECT_TRUE(deleted);
    EXPECT_EQ(tree.get_size(), 1U);
    EXPECT_TRUE(tree.contains(12));
    EXPECT_FALSE(tree.contains(8));
}

TEST(AVLTreeBasicFunctions, DeleteNodePromotesChildOfNonRootNode) {
    //prepare
    AVLTree<int> tree;
    for (int key : {8, 4, 12, 6}) tree.insert(key);
    const auto* child = &tree.find(6);

    //act
    const bool deleted = tree.delete_node(4);

    //assert
    EXPECT_TRUE(deleted);
    EXPECT_FALSE(tree.contains(4));
    EXPECT_EQ(&tree.find(6), child);
}

TEST(AVLTreeBasicFunctions, DeleteNodeReplacesRootWithImmediateSuccessor) {
    //prepare
    AVLTree<int> tree;
    for (int key : {8, 3, 12, 14}) tree.insert(key);
    const auto* successor = &tree.find(12);

    //act
    const bool deleted = tree.delete_node(8);

    //assert
    EXPECT_TRUE(deleted);
    EXPECT_FALSE(tree.contains(8));
    EXPECT_EQ(&tree.find(12), successor);
    EXPECT_TRUE(tree.contains(14));
}

TEST(AVLTreeBasicFunctions, DeleteNodeKeepsDeepSuccessorsRightChild) {
    //prepare
    AVLTree<int> tree;
    for (int key : {8, 4, 16, 2, 6, 12, 20, 14}) tree.insert(key);
    const auto* child = &tree.find(14);

    //act
    const bool deleted = tree.delete_node(8);

    //assert
    EXPECT_TRUE(deleted);
    EXPECT_FALSE(tree.contains(8));
    EXPECT_EQ(&tree.find(14), child);
}

TEST(AVLTreeBasicFunctions, DeleteNodeRemovesOnlyMatchingDictionaryEntry) {
    //prepare
    AVLTree<int, std::string> tree;
    tree.insert({42, "Анна"});
    tree.insert({43, "Борис"});

    //act
    const bool deleted = tree.delete_node(42);

    //assert
    EXPECT_TRUE(deleted);
    EXPECT_FALSE(tree.contains(42));
    EXPECT_EQ(tree.find(43).value, "Борис");
}

TEST(AVLTreeBasicFunctions, ContainsReturnsFalseForEmptyTree) {
    //prepare
    AVLTree<int> tree;

    //act
    const bool found = tree.contains(8);

    //assert
    EXPECT_FALSE(found);
}

TEST(AVLTreeBasicFunctions, ContainsFindsRoot) {
    //prepare
    AVLTree<int> tree;
    tree.insert(8);

    //act
    const bool found = tree.contains(8);

    //assert
    EXPECT_TRUE(found);
}

TEST(AVLTreeBasicFunctions, ContainsFindsLeftDescendant) {
    //prepare
    AVLTree<int> tree;
    for (int key : {8, 4, 12, 2}) tree.insert(key);

    //act
    const bool found = tree.contains(2);

    //assert
    EXPECT_TRUE(found);
}

TEST(AVLTreeBasicFunctions, ContainsFindsRightDescendant) {
    //prepare
    AVLTree<int> tree;
    for (int key : {8, 4, 12, 14}) tree.insert(key);

    //act
    const bool found = tree.contains(14);

    //assert
    EXPECT_TRUE(found);
}

TEST(AVLTreeBasicFunctions, ContainsReturnsFalseBetweenNeighbors) {
    //prepare
    AVLTree<int> tree;
    for (int key : {8, 4, 12, 6}) tree.insert(key);

    //act
    const bool found = tree.contains(5);

    //assert
    EXPECT_FALSE(found);
}

TEST(AVLTreeBasicFunctions, ContainsFindsDictionaryKey) {
    //prepare
    AVLTree<int, std::string> tree;
    tree.insert({7, "Анна"});

    //act
    const bool found = tree.contains(7);

    //assert
    EXPECT_TRUE(found);
}

TEST(AVLTreeBasicFunctions, FindReturnsRootKey) {
    //prepare
    AVLTree<int> tree;
    tree.insert(8);

    //act
    const int& key = tree.find(8);

    //assert
    EXPECT_EQ(key, 8);
}

TEST(AVLTreeBasicFunctions, FindReturnsLeftDescendant) {
    //prepare
    AVLTree<int> tree;
    for (int key : {8, 4, 12, 2}) tree.insert(key);

    //act
    const int& key = tree.find(2);

    //assert
    EXPECT_EQ(key, 2);
}

TEST(AVLTreeBasicFunctions, FindReturnsRightDescendant) {
    //prepare
    AVLTree<int> tree;
    for (int key : {8, 4, 12, 14}) tree.insert(key);

    //act
    const int& key = tree.find(14);

    //assert
    EXPECT_EQ(key, 14);
}

TEST(AVLTreeBasicFunctions, FindThrowsForEmptyTree) {
    //prepare
    AVLTree<int> tree;
    bool threw = false;

    //act
    try {
        (void)tree.find(8);
    } catch (const std::out_of_range&) {
        threw = true;
    }

    //assert
    EXPECT_TRUE(threw);
}

TEST(AVLTreeBasicFunctions, FindThrowsForMissingKey) {
    //prepare
    AVLTree<int> tree;
    for (int key : {8, 4, 12}) tree.insert(key);
    bool threw = false;

    //act
    try {
        (void)tree.find(5);
    } catch (const std::out_of_range&) {
        threw = true;
    }

    //assert
    EXPECT_TRUE(threw);
}

TEST(AVLTreeBasicFunctions, FindReturnsDictionaryEntry) {
    //prepare
    AVLTree<int, std::string> tree;
    const AVLTree<int, std::string>::KeyValue inserted{42, "Анна"};
    tree.insert(inserted);

    //act
    const AVLTree<int, std::string>::KeyValue& entry = tree.find(42);

    //assert
    EXPECT_EQ(entry.key, 42);
    EXPECT_EQ(entry.value, "Анна");
}

TEST(AVLTreeBasicFunctions, FindValueReturnsValueFromChild) {
    //prepare
    AVLTree<int, std::string> tree;
    tree.insert({42, "Анна"});
    tree.insert({43, "Борис"});

    //act
    const auto& value = tree.find_value(43);

    //assert
    EXPECT_EQ(value, "Борис");
}

TEST(AVLTreeBasicFunctions, FindValueAllowsChangingMappedValue) {
    //prepare
    AVLTree<int, std::string> tree;
    tree.insert({42, "Анна"});

    //act
    tree.find_value(42) = "Борис";

    //assert
    EXPECT_EQ(tree.find(42).value, "Борис");
}

TEST(AVLTreeBasicFunctions, FindValueThrowsForEmptyDictionary) {
    //prepare
    AVLTree<int, std::string> tree;
    bool threw = false;

    //act
    try {
        (void)tree.find_value(42);
    } catch (const std::out_of_range&) {
        threw = true;
    }

    //assert
    EXPECT_TRUE(threw);
}

TEST(AVLTreeBasicFunctions, FindValueThrowsForMissingDictionaryKey) {
    //prepare
    AVLTree<int, std::string> tree;
    tree.insert({42, "Анна"});
    bool threw = false;

    //act
    try {
        (void)tree.find_value(43);
    } catch (const std::out_of_range&) {
        threw = true;
    }

    //assert
    EXPECT_TRUE(threw);
}

TEST(AVLTreeBasicFunctions, GetSizeReturnsZeroForEmptyTree) {
    //prepare
    AVLTree<int> tree;

    //act
    const auto size = tree.get_size();

    //assert
    EXPECT_EQ(size, 0U);
}

TEST(AVLTreeBasicFunctions, GetSizeCountsUniqueKeys) {
    //prepare
    AVLTree<int> tree;
    for (int key : {8, 3, 12, 3}) tree.insert(key);

    //act
    const auto size = tree.get_size();

    //assert
    EXPECT_EQ(size, 3U);
}

TEST(AVLTreeBasicFunctions, GetSizeCountsRemainingNodes) {
    //prepare
    AVLTree<int> tree;
    for (int key : {8, 3, 12}) tree.insert(key);
    tree.delete_node(8);

    //act
    const auto size = tree.get_size();

    //assert
    EXPECT_EQ(size, 2U);
}

TEST(AVLTreeBasicFunctions, VisitPreorderSkipsEmptyTree) {
    //prepare
    AVLTree<int> tree;
    bool visited = false;

    //act
    tree.visit_preorder([&visited](int, int) { visited = true; });

    //assert
    EXPECT_FALSE(visited);
}

TEST(AVLTreeBasicFunctions, VisitPreorderReportsRootAtDepthZero) {
    //prepare
    AVLTree<int> tree;
    tree.insert(8);
    std::vector<int> keys;
    std::vector<int> depths;

    //act
    tree.visit_preorder([&keys, &depths](int key, int depth) {
        keys.push_back(key);
        depths.push_back(depth);
    });

    //assert
    EXPECT_EQ(keys, (std::vector<int>{8}));
    EXPECT_EQ(depths, (std::vector<int>{0}));
}

TEST(AVLTreeBasicFunctions, VisitPreorderReportsBranchesInOrder) {
    //prepare
    AVLTree<int> tree;
    for (int key : {4, 2, 6, 1, 3, 7}) tree.insert(key);
    std::vector<int> keys;
    std::vector<int> depths;

    //act
    tree.visit_preorder([&keys, &depths](int key, int depth) {
        keys.push_back(key);
        depths.push_back(depth);
    });

    //assert
    EXPECT_EQ(keys, (std::vector<int>{4, 2, 1, 3, 6, 7}));
    EXPECT_EQ(depths, (std::vector<int>{0, 1, 2, 2, 1, 2}));
}

TEST(AVLTreeBasicFunctions, VisitPreorderPassesDictionaryValue) {
    //prepare
    AVLTree<int, std::string> tree;
    tree.insert({8, "Анна"});
    std::string value;

    //act
    tree.visit_preorder([&value](const auto& entry, int) { value = entry.value; });

    //assert
    EXPECT_EQ(value, "Анна");
}

TEST(AVLTreeBasicFunctions, TraversalStopsAfterSuccessfulInsert) {
    AVLTree<int> tree;
    tree.insert(1);
    tree.insert(2);
    int visits = 0;

    EXPECT_THROW(tree.visit_preorder([&](int, int) {
        ++visits;
        EXPECT_TRUE(tree.insert(3));
    }), std::logic_error);

    EXPECT_EQ(visits, 1);
    EXPECT_EQ(tree.get_size(), 3U);
    EXPECT_TRUE(tree.contains(3));
}

TEST(AVLTreeBasicFunctions, TraversalAllowsNestedReadsAndNonStructuralChanges) {
    IntTree tree;
    for (int key : {2, 1, 3}) tree.insert({key, 0});
    AVLTree<int> other;
    std::vector<std::pair<int, int>> visited;

    tree.visit_preorder([&](const auto& entry, int depth) {
        if (entry.key == 1) {
            int count = 0;
            tree.visit_preorder([&count](const auto&, int) { ++count; });
            EXPECT_EQ(count, 3);
            EXPECT_TRUE(other.insert(entry.key));
            EXPECT_FALSE(tree.insert(entry));
            EXPECT_FALSE(tree.delete_node(4));
            tree.find_value(3) = 42;
        }
        visited.emplace_back(entry.key, depth);
    });

    EXPECT_EQ(visited, (std::vector<std::pair<int, int>>{{2, 0}, {1, 1}, {3, 1}}));
    EXPECT_EQ(tree.find_value(3), 42);
}

TEST(AVLTreeBasicFunctions, TraversalKeepsRemovedEntryAliveUntilCallbackReturns) {
    AVLTree<int, std::shared_ptr<int>> tree;
    tree.insert({1, std::make_shared<int>(42)});
    std::weak_ptr<int> value = tree.find_value(1);

    EXPECT_THROW(tree.visit_preorder([&](const auto& entry, int) {
        EXPECT_TRUE(tree.delete_node(entry.key));
        ASSERT_FALSE(value.expired());
        EXPECT_EQ(*entry.value, 42);
    }), std::logic_error);

    EXPECT_EQ(tree.get_size(), 0U);
    EXPECT_TRUE(value.expired());
}

TEST(AVLTreeBasicFunctions, TraversalDetectsReplacedPendingNodeAtSameSize) {
    AVLTree<int> tree;
    for (int key : {2, 1, 3}) tree.insert(key);
    std::vector<int> visited;

    EXPECT_THROW(tree.visit_preorder([&](int key, int) {
        visited.push_back(key);
        if (key == 1) {
            EXPECT_TRUE(tree.delete_node(3));
            EXPECT_TRUE(tree.insert(4));
        }
    }), std::logic_error);

    EXPECT_EQ(visited, (std::vector<int>{2, 1}));
    EXPECT_EQ(tree.get_size(), 3U);
    EXPECT_TRUE(tree.contains(4));
}

TEST(AVLTreeBasicFunctions, TraversalDetectsMoveFromSource) {
    AVLTree<int> tree;
    tree.insert(1);

    EXPECT_THROW(tree.visit_preorder([&tree](int, int) {
        AVLTree<int> moved(std::move(tree));
        EXPECT_TRUE(moved.contains(1));
    }), std::logic_error);

    EXPECT_EQ(tree.get_size(), 0U);
    EXPECT_TRUE(tree.insert(2));
}

TEST(AVLTreeBasicFunctions, FindFirstStopsAfterCandidateIsDeleted) {
    AVLTree<int> tree;
    tree.insert(2);
    tree.insert(1);

    EXPECT_THROW(tree.find_first([&tree](int key) {
        if (key == 1) tree.delete_node(2);
        return true;
    }), std::logic_error);

    EXPECT_EQ(tree.get_size(), 1U);
    EXPECT_FALSE(tree.contains(2));
}

TEST(AVLTreeBasicFunctions, TraversalPropagatesCallbackExceptionAfterMutation) {
    AVLTree<int> tree;
    tree.insert(1);

    EXPECT_THROW(tree.visit_preorder([&tree](int key, int) {
        tree.delete_node(key);
        throw std::runtime_error("visit");
    }), std::runtime_error);

    EXPECT_EQ(tree.get_size(), 0U);
}

TEST(AVLTreeBasicFunctions, SuccessorKeepsAddressThroughEraseAndMove) {
    IntTree tree;
    for (int key : {8, 4, 16, 2, 6, 12, 20, 14}) tree.insert({key, key});
    const int* successor = &tree.find_value(12);

    ASSERT_TRUE(tree.delete_node(8));
    EXPECT_EQ(&tree.find_value(12), successor);
    IntTree moved(std::move(tree));

    EXPECT_EQ(tree.get_size(), 0U);
    EXPECT_EQ(&moved.find_value(12), successor);
}
