#include "binary_search_tree.h"

#include <gtest/gtest.h>

#include <string>
#include <vector>

TEST(BinarySearchTreeHigherOrderFunctions, MapReturnsEmptyTreeForEmptyInput) {
    //prepare
    BinarySearchTree<int> tree;

    //act
    const auto result = tree.map([](int key) { return key * 2; });

    //assert
    EXPECT_EQ(result.get_size(), 0U);
}

TEST(BinarySearchTreeHigherOrderFunctions, MapTransformsOnlyKey) {
    //prepare
    BinarySearchTree<int> tree;
    tree.insert(7);

    //act
    const auto result = tree.map([](int key) { return key * 2; });

    //assert
    EXPECT_TRUE(result.contains(14));
    EXPECT_FALSE(result.contains(7));
}

TEST(BinarySearchTreeHigherOrderFunctions, MapReordersTransformedKeys) {
    //prepare
    BinarySearchTree<int> tree;
    for (int key : {2, 1, 3}) tree.insert(key);

    //act
    const auto result = tree.map([](int key) { return -key; });

    //assert
    EXPECT_EQ(result.get_size(), 3U);
    EXPECT_TRUE(result.contains(-1));
    EXPECT_TRUE(result.contains(-2));
    EXPECT_TRUE(result.contains(-3));
}

TEST(BinarySearchTreeHigherOrderFunctions, MapMergesEquivalentKeys) {
    //prepare
    BinarySearchTree<int> tree;
    for (int key : {2, 1, 3}) tree.insert(key);

    //act
    const auto result = tree.map([](int) { return 9; });

    //assert
    EXPECT_EQ(result.get_size(), 1U);
    EXPECT_TRUE(result.contains(9));
}

TEST(BinarySearchTreeHigherOrderFunctions, MapTransformsDictionaryEntry) {
    //prepare
    BinarySearchTree<int, std::string> tree;
    tree.insert({2, "A"});

    //act
    const auto result = tree.map([](const auto& entry) {
        return KeyValue<int, std::string>{entry.key + 1, entry.value + "!"};
    });

    //assert
    EXPECT_FALSE(result.contains(2));
    EXPECT_EQ(result.find(3).value, "A!");
}

TEST(BinarySearchTreeHigherOrderFunctions, MapKeepsFirstDictionaryValueOnCollision) {
    //prepare
    BinarySearchTree<int, std::string> tree;
    tree.insert({2, "A"});
    tree.insert({1, "B"});

    //act
    const auto result = tree.map([](const auto& entry) {
        return KeyValue<int, std::string>{1, entry.value};
    });

    //assert
    EXPECT_EQ(result.get_size(), 1U);
    EXPECT_EQ(result.find(1).value, "A");
}

TEST(BinarySearchTreeHigherOrderFunctions, MapBuildsBalancedTree) {
    //prepare
    BinarySearchTree<int> tree;
    for (int key : {2, 1, 3}) tree.insert(key);

    //act
    const auto result = tree.map([](int key) { return key < 3 ? 3 - key : key; });

    //assert
    EXPECT_EQ(result.get_height(), 2);
}

TEST(BinarySearchTreeHigherOrderFunctions, MapLeavesInputValuesIntact) {
    //prepare
    BinarySearchTree<int, std::string> tree;
    tree.insert({2, "A"});

    //act
    const auto result = tree.map([](const auto& entry) {
        return KeyValue<int, std::string>{entry.key, entry.value + "!"};
    });

    //assert
    EXPECT_EQ(tree.find(2).value, "A");
    EXPECT_EQ(result.find(2).value, "A!");
}

TEST(BinarySearchTreeHigherOrderFunctions, WhereReturnsEmptyTreeForEmptyInput) {
    //prepare
    BinarySearchTree<int> tree;

    //act
    const auto result = tree.where([](int) { return true; });

    //assert
    EXPECT_EQ(result.get_size(), 0U);
}

TEST(BinarySearchTreeHigherOrderFunctions, WhereKeepsSingleMatchingNode) {
    //prepare
    BinarySearchTree<int> tree;
    tree.insert(8);

    //act
    const auto result = tree.where([](int key) { return key % 2 == 0; });

    //assert
    EXPECT_EQ(result.get_size(), 1U);
    EXPECT_TRUE(result.contains(8));
}

TEST(BinarySearchTreeHigherOrderFunctions, WhereReturnsEmptyTreeWhenNothingMatches) {
    //prepare
    BinarySearchTree<int> tree;
    for (int key : {3, 1, 5}) tree.insert(key);

    //act
    const auto result = tree.where([](int key) { return key % 2 == 0; });

    //assert
    EXPECT_EQ(result.get_size(), 0U);
}

TEST(BinarySearchTreeHigherOrderFunctions, WhereKeepsAllNodesWhenAllMatch) {
    //prepare
    BinarySearchTree<int> tree;
    for (int key : {2, 1, 3}) tree.insert(key);

    //act
    const auto result = tree.where([](int key) { return key > 0; });

    //assert
    EXPECT_EQ(result.get_size(), 3U);
    EXPECT_TRUE(result.contains(1));
    EXPECT_TRUE(result.contains(2));
    EXPECT_TRUE(result.contains(3));
}

TEST(BinarySearchTreeHigherOrderFunctions, WhereVisitsBothBranchesOfRejectedRoot) {
    //prepare
    BinarySearchTree<int> tree;
    for (int key : {3, 2, 4, 5}) tree.insert(key);

    //act
    const auto result = tree.where([](int key) { return key % 2 == 0; });

    //assert
    EXPECT_EQ(result.get_size(), 2U);
    EXPECT_TRUE(result.contains(2));
    EXPECT_TRUE(result.contains(4));
    EXPECT_FALSE(result.contains(3));
}

TEST(BinarySearchTreeHigherOrderFunctions, WhereBuildsBalancedTree) {
    //prepare
    BinarySearchTree<int> tree;
    for (int key : {4, 2, 6, 1, 3, 5, 7}) tree.insert(key);

    //act
    const auto result = tree.where([](int key) { return key == 4 || key >= 6; });

    //assert
    EXPECT_EQ(result.get_height(), 2);
}

TEST(BinarySearchTreeHigherOrderFunctions, WhereUsesDictionaryValueInPredicate) {
    //prepare
    BinarySearchTree<int, std::string> tree;
    tree.insert({2, "A"});
    tree.insert({1, "B"});

    //act
    const auto result = tree.where([](const auto& entry) { return entry.value == "B"; });

    //assert
    EXPECT_EQ(result.get_size(), 1U);
    EXPECT_EQ(result.find(1).value, "B");
}

TEST(BinarySearchTreeHigherOrderFunctions, WhereLeavesRejectedKeyInInput) {
    //prepare
    BinarySearchTree<int> tree;
    for (int key : {2, 1, 3}) tree.insert(key);

    //act
    const auto result = tree.where([](int key) { return key > 1; });

    //assert
    EXPECT_TRUE(tree.contains(1));
    EXPECT_FALSE(result.contains(1));
}

TEST(BinarySearchTreeHigherOrderFunctions, ReduceReturnsInitialValueForEmptyTree) {
    //prepare
    BinarySearchTree<int> tree;

    //act
    const int result = tree.reduce([](int key, int sum) { return key + sum; }, 7);

    //assert
    EXPECT_EQ(result, 7);
}

TEST(BinarySearchTreeHigherOrderFunctions, ReduceAccumulatesOnlyKeyWithInitialValue) {
    //prepare
    BinarySearchTree<int> tree;
    tree.insert(8);

    //act
    const int result = tree.reduce([](int key, int sum) { return key + sum; }, 5);

    //assert
    EXPECT_EQ(result, 13);
}

TEST(BinarySearchTreeHigherOrderFunctions, ReduceFollowsPreorderAfterRotation) {
    //prepare
    BinarySearchTree<int> tree;
    for (int key : {1, 2, 3}) tree.insert(key);

    //act
    const int result = tree.reduce([](int key, int order) { return order * 10 + key; }, 0);

    //assert
    EXPECT_EQ(result, 213);
}

TEST(BinarySearchTreeHigherOrderFunctions, ReduceContinuesWithRightBranchAfterLeftSubtree) {
    //prepare
    BinarySearchTree<int> tree;
    for (int key : {4, 2, 6, 1, 3}) tree.insert(key);

    //act
    const int result = tree.reduce([](int key, int order) { return order * 10 + key; }, 0);

    //assert
    EXPECT_EQ(result, 42136);
}

TEST(BinarySearchTreeHigherOrderFunctions, ReduceUsesDictionaryValues) {
    //prepare
    BinarySearchTree<int, std::string> tree;
    tree.insert({2, "A"});
    tree.insert({1, "B"});

    //act
    const auto result = tree.reduce([](const auto& entry, std::string text) {
        return text + entry.value;
    }, std::string{"X"});

    //assert
    EXPECT_EQ(result, "XAB");
}

TEST(BinarySearchTreeHigherOrderFunctions, ReduceSupportsAccumulatorOfDifferentType) {
    //prepare
    BinarySearchTree<int> tree;
    for (int key : {2, 1, 3}) tree.insert(key);

    //act
    const auto result = tree.reduce([](int value, std::vector<int> values) {
        values.push_back(value);
        return values;
    }, std::vector<int>{9});

    //assert
    EXPECT_EQ(result, (std::vector<int>{9, 2, 1, 3}));
}
