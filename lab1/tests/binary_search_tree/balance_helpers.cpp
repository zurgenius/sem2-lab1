#include "avl_tree.h"

#include <gtest/gtest.h>

#include <string>
#include <vector>

TEST(AVLTreeBalanceHelpers, GetHeightReturnsZeroForEmptyTree) {
    //prepare
    AVLTree<int> tree;

    //act
    const int height = tree.get_height();

    //assert
    EXPECT_EQ(height, 0);
}

TEST(AVLTreeBalanceHelpers, GetHeightReturnsOneForRootWithoutChildren) {
    //prepare
    AVLTree<int> tree;
    tree.insert(8);

    //act
    const int height = tree.get_height();

    //assert
    EXPECT_EQ(height, 1);
}

TEST(AVLTreeBalanceHelpers, GetHeightReturnsDepthOfDeepestBranch) {
    //prepare
    AVLTree<int> tree;
    for (int key : {4, 2, 6, 1}) tree.insert(key);

    //act
    const int height = tree.get_height();

    //assert
    EXPECT_EQ(height, 3);
}

TEST(AVLTreeBalanceHelpers, InsertUpdatesHeightAlongPathWithoutRotation) {
    //prepare
    AVLTree<int> tree;
    for (int key : {4, 2, 6}) tree.insert(key);

    //act
    const bool inserted = tree.insert(1);

    //assert
    EXPECT_TRUE(inserted);
    EXPECT_EQ(tree.get_height(), 3);
}

TEST(AVLTreeBalanceHelpers, DeleteNodeUpdatesHeightAlongPathWithoutRotation) {
    //prepare
    AVLTree<int> tree;
    for (int key : {4, 2, 6, 1}) tree.insert(key);

    //act
    const bool deleted = tree.delete_node(1);

    //assert
    EXPECT_TRUE(deleted);
    EXPECT_EQ(tree.get_height(), 2);
}

TEST(AVLTreeBalanceHelpers, DeleteNodeKeepsHeightWithAnotherDeepestBranch) {
    //prepare
    AVLTree<int> tree;
    for (int key : {4, 2, 6, 1, 7}) tree.insert(key);

    //act
    const bool deleted = tree.delete_node(1);

    //assert
    EXPECT_TRUE(deleted);
    EXPECT_EQ(tree.get_height(), 3);
}

TEST(AVLTreeBalanceHelpers, InsertAllowsBalanceFactorOfOne) {
    //prepare
    AVLTree<int> tree;
    tree.insert(4);

    //act
    tree.insert(2);

    //assert
    std::vector<int> keys;
    tree.visit_preorder([&keys](int key, int) { keys.push_back(key); });
    EXPECT_EQ(keys, (std::vector<int>{4, 2}));
}

TEST(AVLTreeBalanceHelpers, InsertAllowsBalanceFactorOfMinusOne) {
    //prepare
    AVLTree<int> tree;
    tree.insert(4);

    //act
    tree.insert(6);

    //assert
    std::vector<int> keys;
    tree.visit_preorder([&keys](int key, int) { keys.push_back(key); });
    EXPECT_EQ(keys, (std::vector<int>{4, 6}));
}

TEST(AVLTreeBalanceHelpers, InsertRotatesRightForLeftLeftCase) {
    //prepare
    AVLTree<int> tree;
    for (int key : {3, 2}) tree.insert(key);

    //act
    tree.insert(1);

    //assert
    std::vector<int> keys;
    tree.visit_preorder([&keys](int key, int) { keys.push_back(key); });
    EXPECT_EQ(keys, (std::vector<int>{2, 1, 3}));
    EXPECT_EQ(tree.get_height(), 2);
}

TEST(AVLTreeBalanceHelpers, InsertRotatesLeftForRightRightCase) {
    //prepare
    AVLTree<int> tree;
    for (int key : {1, 2}) tree.insert(key);

    //act
    tree.insert(3);

    //assert
    std::vector<int> keys;
    tree.visit_preorder([&keys](int key, int) { keys.push_back(key); });
    EXPECT_EQ(keys, (std::vector<int>{2, 1, 3}));
    EXPECT_EQ(tree.get_height(), 2);
}

TEST(AVLTreeBalanceHelpers, InsertRotatesLeftThenRightForLeftRightCase) {
    //prepare
    AVLTree<int> tree;
    for (int key : {3, 1}) tree.insert(key);

    //act
    tree.insert(2);

    //assert
    std::vector<int> keys;
    tree.visit_preorder([&keys](int key, int) { keys.push_back(key); });
    EXPECT_EQ(keys, (std::vector<int>{2, 1, 3}));
    EXPECT_EQ(tree.get_height(), 2);
}

TEST(AVLTreeBalanceHelpers, InsertRotatesRightThenLeftForRightLeftCase) {
    //prepare
    AVLTree<int> tree;
    for (int key : {1, 3}) tree.insert(key);

    //act
    tree.insert(2);

    //assert
    std::vector<int> keys;
    tree.visit_preorder([&keys](int key, int) { keys.push_back(key); });
    EXPECT_EQ(keys, (std::vector<int>{2, 1, 3}));
    EXPECT_EQ(tree.get_height(), 2);
}

TEST(AVLTreeBalanceHelpers, InsertLeftRotationKeepsPivotInnerSubtree) {
    //prepare
    AVLTree<int> tree;
    for (int key : {4, 2, 8, 6, 10}) tree.insert(key);

    //act
    tree.insert(9);

    //assert
    std::vector<int> keys;
    tree.visit_preorder([&keys](int key, int) { keys.push_back(key); });
    EXPECT_EQ(keys, (std::vector<int>{8, 4, 2, 6, 10, 9}));
}

TEST(AVLTreeBalanceHelpers, InsertRightRotationKeepsPivotInnerSubtree) {
    //prepare
    AVLTree<int> tree;
    for (int key : {8, 4, 10, 2, 6}) tree.insert(key);

    //act
    tree.insert(3);

    //assert
    std::vector<int> keys;
    tree.visit_preorder([&keys](int key, int) { keys.push_back(key); });
    EXPECT_EQ(keys, (std::vector<int>{4, 2, 3, 8, 6, 10}));
}

TEST(AVLTreeBalanceHelpers, InsertRebalancesAncestorBelowRoot) {
    //prepare
    AVLTree<int> tree;
    for (int key : {8, 4, 12, 2, 10, 14, 15}) tree.insert(key);

    //act
    tree.insert(1);

    //assert
    std::vector<int> keys;
    tree.visit_preorder([&keys](int key, int) { keys.push_back(key); });
    EXPECT_EQ(keys, (std::vector<int>{8, 2, 1, 4, 12, 10, 14, 15}));
}

TEST(AVLTreeBalanceHelpers, InsertRotationPreservesMappedValueReference) {
    //prepare
    AVLTree<int, std::string> tree;
    tree.insert({3, "A"});
    tree.insert({1, "B"});
    const auto* value = &tree.find_value(3);

    //act
    tree.insert({2, "C"});

    //assert
    EXPECT_EQ(&tree.find_value(3), value);
    EXPECT_EQ(tree.find_value(3), "A");
}

TEST(AVLTreeBalanceHelpers, DeleteNodeRotatesRightWithBalancedLeftChild) {
    //prepare
    AVLTree<int> tree;
    for (int key : {4, 2, 5, 1, 3}) tree.insert(key);

    //act
    tree.delete_node(5);

    //assert
    std::vector<int> keys;
    tree.visit_preorder([&keys](int key, int) { keys.push_back(key); });
    EXPECT_EQ(keys, (std::vector<int>{2, 1, 4, 3}));
}

TEST(AVLTreeBalanceHelpers, DeleteNodeRotatesLeftWithBalancedRightChild) {
    //prepare
    AVLTree<int> tree;
    for (int key : {2, 1, 4, 3, 5}) tree.insert(key);

    //act
    tree.delete_node(1);

    //assert
    std::vector<int> keys;
    tree.visit_preorder([&keys](int key, int) { keys.push_back(key); });
    EXPECT_EQ(keys, (std::vector<int>{4, 2, 3, 5}));
}

TEST(AVLTreeBalanceHelpers, DeleteNodeRotatesLeftThenRight) {
    //prepare
    AVLTree<int> tree;
    for (int key : {5, 2, 7, 4}) tree.insert(key);

    //act
    tree.delete_node(7);

    //assert
    std::vector<int> keys;
    tree.visit_preorder([&keys](int key, int) { keys.push_back(key); });
    EXPECT_EQ(keys, (std::vector<int>{4, 2, 5}));
}

TEST(AVLTreeBalanceHelpers, DeleteNodeRotatesRightThenLeft) {
    //prepare
    AVLTree<int> tree;
    for (int key : {5, 3, 8, 6}) tree.insert(key);

    //act
    tree.delete_node(3);

    //assert
    std::vector<int> keys;
    tree.visit_preorder([&keys](int key, int) { keys.push_back(key); });
    EXPECT_EQ(keys, (std::vector<int>{6, 5, 8}));
}

TEST(AVLTreeBalanceHelpers, DeleteNodeRebalancesAncestorBelowRoot) {
    //prepare
    AVLTree<int> tree;
    for (int key : {8, 4, 12, 2, 5, 10, 14, 1, 3}) tree.insert(key);

    //act
    tree.delete_node(5);

    //assert
    std::vector<int> keys;
    tree.visit_preorder([&keys](int key, int) { keys.push_back(key); });
    EXPECT_EQ(keys, (std::vector<int>{8, 2, 1, 4, 3, 12, 10, 14}));
}

TEST(AVLTreeBalanceHelpers, DeleteNodeRebalancesSuccessorPath) {
    //prepare
    AVLTree<int> tree;
    for (int key : {16, 8, 24, 4, 12, 20, 28, 2, 6, 10, 14, 26, 30}) tree.insert(key);

    //act
    tree.delete_node(tree.find(16));

    //assert
    std::vector<int> keys;
    tree.visit_preorder([&keys](int key, int) { keys.push_back(key); });
    EXPECT_EQ(keys, (std::vector<int>{20, 8, 4, 2, 6, 12, 10, 14, 28, 24, 26, 30}));
    EXPECT_EQ(tree.get_height(), 4);
}

TEST(AVLTreeBalanceHelpers, SortedUpdatesKeepTreeShallow) {
    AVLTree<int> tree;
    for (int key = 0; key < 10000; ++key) {
        ASSERT_TRUE(tree.insert(key));
    }
    EXPECT_LE(tree.get_height(), 18);

    for (int key = 0; key < 5000; ++key) {
        ASSERT_TRUE(tree.delete_node(key));
    }
    EXPECT_LE(tree.get_height(), 17);
    EXPECT_EQ(tree.get_size(), 5000U);
}
