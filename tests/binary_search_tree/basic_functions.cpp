#include "binary_search_tree.h"

#include <gtest/gtest.h>

#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

TEST(BinarySearchTreeBasicFunctions, InsertIntoEmptyTree) {
    //prepare
    BinarySearchTree<int> tree;

    //act
    const bool inserted = tree.insert(8);

    //assert
    EXPECT_TRUE(inserted);
    EXPECT_TRUE(tree.contains(8));
}

TEST(BinarySearchTreeBasicFunctions, InsertAddsLeftChild) {
    //prepare
    BinarySearchTree<int> tree;
    tree.insert(8);

    //act
    const bool inserted = tree.insert(3);

    //assert
    EXPECT_TRUE(inserted);
    EXPECT_TRUE(tree.contains(3));
}

TEST(BinarySearchTreeBasicFunctions, InsertAddsRightChild) {
    //prepare
    BinarySearchTree<int> tree;
    tree.insert(8);

    //act
    const bool inserted = tree.insert(12);

    //assert
    EXPECT_TRUE(inserted);
    EXPECT_TRUE(tree.contains(12));
}

TEST(BinarySearchTreeBasicFunctions, InsertRejectsDuplicateRoot) {
    //prepare
    BinarySearchTree<int> tree;
    tree.insert(8);

    //act
    const bool inserted = tree.insert(8);

    //assert
    EXPECT_FALSE(inserted);
    EXPECT_EQ(tree.get_size(), 1U);
}

TEST(BinarySearchTreeBasicFunctions, InsertRejectsDuplicateDescendant) {
    //prepare
    BinarySearchTree<int> tree;
    for (int key : {8, 4, 12, 6}) tree.insert(key);

    //act
    const bool inserted = tree.insert(6);

    //assert
    EXPECT_FALSE(inserted);
    EXPECT_EQ(tree.get_size(), 4U);
}

TEST(BinarySearchTreeBasicFunctions, InsertAcceptsValueWithoutOrdering) {
    //prepare
    BinarySearchTree<int, std::weak_ptr<int>> tree;
    const auto value = std::make_shared<int>(42);
    tree.insert({5, value});

    //act
    const bool inserted = tree.insert({2, value});

    //assert
    EXPECT_TRUE(inserted);
    EXPECT_FALSE(tree.find(2).value.expired());
}

TEST(BinarySearchTreeBasicFunctions, InsertLeavesOriginalDictionaryValueOnDuplicate) {
    //prepare
    BinarySearchTree<int, std::string> tree;
    tree.insert({42, "Анна"});

    //act
    const bool inserted = tree.insert({42, "Борис"});

    //assert
    EXPECT_FALSE(inserted);
    EXPECT_EQ(tree.find(42).value, "Анна");
}

TEST(BinarySearchTreeBasicFunctions, DeleteNodeReturnsFalseForEmptyTree) {
    //prepare
    BinarySearchTree<int> tree;

    //act
    const bool deleted = tree.delete_node(8);

    //assert
    EXPECT_FALSE(deleted);
}

TEST(BinarySearchTreeBasicFunctions, DeleteNodeReturnsFalseForMissingKey) {
    //prepare
    BinarySearchTree<int> tree;
    for (int key : {8, 3, 12}) tree.insert(key);

    //act
    const bool deleted = tree.delete_node(5);

    //assert
    EXPECT_FALSE(deleted);
    EXPECT_EQ(tree.get_size(), 3U);
    EXPECT_TRUE(tree.contains(3));
}

TEST(BinarySearchTreeBasicFunctions, DeleteNodeRemovesOnlyNode) {
    //prepare
    BinarySearchTree<int> tree;
    tree.insert(8);

    //act
    const bool deleted = tree.delete_node(8);

    //assert
    EXPECT_TRUE(deleted);
    EXPECT_EQ(tree.get_size(), 0U);
}

TEST(BinarySearchTreeBasicFunctions, DeleteNodeRemovesLeaf) {
    //prepare
    BinarySearchTree<int> tree;
    for (int key : {8, 3, 12}) tree.insert(key);

    //act
    const bool deleted = tree.delete_node(3);

    //assert
    EXPECT_TRUE(deleted);
    EXPECT_FALSE(tree.contains(3));
    EXPECT_TRUE(tree.contains(8));
    EXPECT_TRUE(tree.contains(12));
}

TEST(BinarySearchTreeBasicFunctions, DeleteNodePromotesOnlyLeftChildOfRoot) {
    //prepare
    BinarySearchTree<int> tree;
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

TEST(BinarySearchTreeBasicFunctions, DeleteNodePromotesOnlyRightChildOfRoot) {
    //prepare
    BinarySearchTree<int> tree;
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

TEST(BinarySearchTreeBasicFunctions, DeleteNodePromotesChildOfNonRootNode) {
    //prepare
    BinarySearchTree<int> tree;
    for (int key : {8, 4, 12, 6}) tree.insert(key);
    const auto* child = &tree.find(6);

    //act
    const bool deleted = tree.delete_node(4);

    //assert
    EXPECT_TRUE(deleted);
    EXPECT_FALSE(tree.contains(4));
    EXPECT_EQ(&tree.find(6), child);
}

TEST(BinarySearchTreeBasicFunctions, DeleteNodeReplacesRootWithImmediateSuccessor) {
    //prepare
    BinarySearchTree<int> tree;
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

TEST(BinarySearchTreeBasicFunctions, DeleteNodeKeepsDeepSuccessorsRightChild) {
    //prepare
    BinarySearchTree<int> tree;
    for (int key : {8, 4, 16, 2, 6, 12, 20, 14}) tree.insert(key);
    const auto* child = &tree.find(14);

    //act
    const bool deleted = tree.delete_node(8);

    //assert
    EXPECT_TRUE(deleted);
    EXPECT_FALSE(tree.contains(8));
    EXPECT_EQ(&tree.find(14), child);
}

TEST(BinarySearchTreeBasicFunctions, DeleteNodeRemovesOnlyMatchingDictionaryEntry) {
    //prepare
    BinarySearchTree<int, std::string> tree;
    tree.insert({42, "Анна"});
    tree.insert({43, "Борис"});

    //act
    const bool deleted = tree.delete_node(42);

    //assert
    EXPECT_TRUE(deleted);
    EXPECT_FALSE(tree.contains(42));
    EXPECT_EQ(tree.find(43).value, "Борис");
}

TEST(BinarySearchTreeBasicFunctions, ContainsReturnsFalseForEmptyTree) {
    //prepare
    BinarySearchTree<int> tree;

    //act
    const bool found = tree.contains(8);

    //assert
    EXPECT_FALSE(found);
}

TEST(BinarySearchTreeBasicFunctions, ContainsFindsRoot) {
    //prepare
    BinarySearchTree<int> tree;
    tree.insert(8);

    //act
    const bool found = tree.contains(8);

    //assert
    EXPECT_TRUE(found);
}

TEST(BinarySearchTreeBasicFunctions, ContainsFindsLeftDescendant) {
    //prepare
    BinarySearchTree<int> tree;
    for (int key : {8, 4, 12, 2}) tree.insert(key);

    //act
    const bool found = tree.contains(2);

    //assert
    EXPECT_TRUE(found);
}

TEST(BinarySearchTreeBasicFunctions, ContainsFindsRightDescendant) {
    //prepare
    BinarySearchTree<int> tree;
    for (int key : {8, 4, 12, 14}) tree.insert(key);

    //act
    const bool found = tree.contains(14);

    //assert
    EXPECT_TRUE(found);
}

TEST(BinarySearchTreeBasicFunctions, ContainsReturnsFalseBetweenNeighbors) {
    //prepare
    BinarySearchTree<int> tree;
    for (int key : {8, 4, 12, 6}) tree.insert(key);

    //act
    const bool found = tree.contains(5);

    //assert
    EXPECT_FALSE(found);
}

TEST(BinarySearchTreeBasicFunctions, ContainsFindsDictionaryKey) {
    //prepare
    BinarySearchTree<int, std::string> tree;
    tree.insert({7, "Анна"});

    //act
    const bool found = tree.contains(7);

    //assert
    EXPECT_TRUE(found);
}

TEST(BinarySearchTreeBasicFunctions, FindReturnsRootKey) {
    //prepare
    BinarySearchTree<int> tree;
    tree.insert(8);

    //act
    const int& key = tree.find(8);

    //assert
    EXPECT_EQ(key, 8);
}

TEST(BinarySearchTreeBasicFunctions, FindReturnsLeftDescendant) {
    //prepare
    BinarySearchTree<int> tree;
    for (int key : {8, 4, 12, 2}) tree.insert(key);

    //act
    const int& key = tree.find(2);

    //assert
    EXPECT_EQ(key, 2);
}

TEST(BinarySearchTreeBasicFunctions, FindReturnsRightDescendant) {
    //prepare
    BinarySearchTree<int> tree;
    for (int key : {8, 4, 12, 14}) tree.insert(key);

    //act
    const int& key = tree.find(14);

    //assert
    EXPECT_EQ(key, 14);
}

TEST(BinarySearchTreeBasicFunctions, FindThrowsForEmptyTree) {
    //prepare
    BinarySearchTree<int> tree;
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

TEST(BinarySearchTreeBasicFunctions, FindThrowsForMissingKey) {
    //prepare
    BinarySearchTree<int> tree;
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

TEST(BinarySearchTreeBasicFunctions, FindReturnsDictionaryEntry) {
    //prepare
    BinarySearchTree<int, std::string> tree;
    tree.insert({42, "Анна"});

    //act
    const auto& entry = tree.find(42);

    //assert
    EXPECT_EQ(entry.key, 42);
    EXPECT_EQ(entry.value, "Анна");
}

TEST(BinarySearchTreeBasicFunctions, FindValueReturnsValueFromChild) {
    //prepare
    BinarySearchTree<int, std::string> tree;
    tree.insert({42, "Анна"});
    tree.insert({43, "Борис"});

    //act
    const auto& value = tree.find_value(43);

    //assert
    EXPECT_EQ(value, "Борис");
}

TEST(BinarySearchTreeBasicFunctions, FindValueAllowsChangingMappedValue) {
    //prepare
    BinarySearchTree<int, std::string> tree;
    tree.insert({42, "Анна"});

    //act
    tree.find_value(42) = "Борис";

    //assert
    EXPECT_EQ(tree.find(42).value, "Борис");
}

TEST(BinarySearchTreeBasicFunctions, FindValueThrowsForEmptyDictionary) {
    //prepare
    BinarySearchTree<int, std::string> tree;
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

TEST(BinarySearchTreeBasicFunctions, FindValueThrowsForMissingDictionaryKey) {
    //prepare
    BinarySearchTree<int, std::string> tree;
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

TEST(BinarySearchTreeBasicFunctions, GetSizeReturnsZeroForEmptyTree) {
    //prepare
    BinarySearchTree<int> tree;

    //act
    const auto size = tree.get_size();

    //assert
    EXPECT_EQ(size, 0U);
}

TEST(BinarySearchTreeBasicFunctions, GetSizeCountsUniqueKeys) {
    //prepare
    BinarySearchTree<int> tree;
    for (int key : {8, 3, 12, 3}) tree.insert(key);

    //act
    const auto size = tree.get_size();

    //assert
    EXPECT_EQ(size, 3U);
}

TEST(BinarySearchTreeBasicFunctions, GetSizeCountsRemainingNodes) {
    //prepare
    BinarySearchTree<int> tree;
    for (int key : {8, 3, 12}) tree.insert(key);
    tree.delete_node(8);

    //act
    const auto size = tree.get_size();

    //assert
    EXPECT_EQ(size, 2U);
}

TEST(BinarySearchTreeBasicFunctions, VisitPreorderSkipsEmptyTree) {
    //prepare
    BinarySearchTree<int> tree;
    bool visited = false;

    //act
    tree.visit_preorder([&](int, int) { visited = true; });

    //assert
    EXPECT_FALSE(visited);
}

TEST(BinarySearchTreeBasicFunctions, VisitPreorderReportsRootAtDepthZero) {
    //prepare
    BinarySearchTree<int> tree;
    tree.insert(8);
    std::vector<int> keys;
    std::vector<int> depths;

    //act
    tree.visit_preorder([&](int key, int depth) {
        keys.push_back(key);
        depths.push_back(depth);
    });

    //assert
    EXPECT_EQ(keys, (std::vector<int>{8}));
    EXPECT_EQ(depths, (std::vector<int>{0}));
}

TEST(BinarySearchTreeBasicFunctions, VisitPreorderReportsBranchesInOrder) {
    //prepare
    BinarySearchTree<int> tree;
    for (int key : {4, 2, 6, 1, 3, 7}) tree.insert(key);
    std::vector<int> keys;
    std::vector<int> depths;

    //act
    tree.visit_preorder([&](int key, int depth) {
        keys.push_back(key);
        depths.push_back(depth);
    });

    //assert
    EXPECT_EQ(keys, (std::vector<int>{4, 2, 1, 3, 6, 7}));
    EXPECT_EQ(depths, (std::vector<int>{0, 1, 2, 2, 1, 2}));
}

TEST(BinarySearchTreeBasicFunctions, VisitPreorderPassesDictionaryValue) {
    //prepare
    BinarySearchTree<int, std::string> tree;
    tree.insert({8, "Анна"});
    std::string value;

    //act
    tree.visit_preorder([&](const auto& entry, int) { value = entry.value; });

    //assert
    EXPECT_EQ(value, "Анна");
}
