#include "avl_tree.h"

#include <gtest/gtest.h>

#include <stdexcept>
#include <string>
#include <type_traits>
#include <vector>

TEST(AVLTreeHigherOrderFunctions, MapReturnsEmptyTreeForEmptyInput) {
    //prepare
    AVLTree<int> tree;

    //act
    const auto result = tree.map([](int key) { return key * 2; });

    //assert
    EXPECT_EQ(result.get_size(), 0U);
}

TEST(AVLTreeHigherOrderFunctions, MapTransformsOnlyKey) {
    //prepare
    AVLTree<int> tree;
    tree.insert(7);

    //act
    const auto result = tree.map([](int key) { return key * 2; });

    //assert
    EXPECT_TRUE(result.contains(14));
    EXPECT_FALSE(result.contains(7));
}

TEST(AVLTreeHigherOrderFunctions, MapReordersTransformedKeys) {
    //prepare
    AVLTree<int> tree;
    for (int key : {2, 1, 3}) tree.insert(key);

    //act
    const auto result = tree.map([](int key) { return -key; });

    //assert
    EXPECT_EQ(result.get_size(), 3U);
    EXPECT_TRUE(result.contains(-1));
    EXPECT_TRUE(result.contains(-2));
    EXPECT_TRUE(result.contains(-3));
}

TEST(AVLTreeHigherOrderFunctions, MapMergesEquivalentKeys) {
    //prepare
    AVLTree<int> tree;
    for (int key : {2, 1, 3}) tree.insert(key);

    //act
    const auto result = tree.map([](int) { return 9; });

    //assert
    EXPECT_EQ(result.get_size(), 1U);
    EXPECT_TRUE(result.contains(9));
}

TEST(AVLTreeHigherOrderFunctions, MapChangesDictionaryValueTypeAndKeepsKey) {
    //prepare
    AVLTree<int, int> tree;
    tree.insert({7, 1});

    //act
    const auto result = tree.map<char>([](int value) { return value == 1 ? 'A' : 'B'; });

    //assert
    static_assert(std::is_same_v<decltype(result), const AVLTree<int, char>>);
    EXPECT_EQ(result.find(7).value, 'A');
}

TEST(AVLTreeHigherOrderFunctions, MapKeepsConstValueType) {
    //prepare
    AVLTree<int, int> tree;
    tree.insert({7, 42});

    //act
    auto result = tree.map<const std::string>([](int value) -> const std::string {
        return std::to_string(value);
    });

    //assert
    static_assert(std::is_same_v<decltype(result), AVLTree<int, const std::string>>);
    static_assert(std::is_same_v<decltype(result.find_value(7)), const std::string&>);
    EXPECT_EQ(result.find_value(7), "42");
}

TEST(AVLTreeHigherOrderFunctions, MapKeepsReferenceToInputValue) {
    //prepare
    AVLTree<int, std::string> tree;
    tree.insert({7, "A"});

    //act
    auto result = tree.map<const std::string&>([](const std::string& value) -> const std::string& {
        return value;
    });

    //assert
    static_assert(std::is_same_v<decltype(result), AVLTree<int, const std::string&>>);
    EXPECT_EQ(&result.find_value(7), &tree.find(7).value);
}

TEST(AVLTreeHigherOrderFunctions, MapKeepsMutableReferenceToExternalValue) {
    //prepare
    std::string value = "A";
    AVLTree<int, int> tree;
    tree.insert({7, 1});

    //act
    auto result = tree.map<std::string&>([&value](int) -> std::string& { return value; });

    //assert
    static_assert(std::is_same_v<decltype(result), AVLTree<int, std::string&>>);
    EXPECT_EQ(&result.find_value(7), &value);
}

TEST(AVLTreeHigherOrderFunctions, MapKeepsDistinctKeysWithEqualValues) {
    //prepare
    AVLTree<int, std::string> tree;
    tree.insert({2, "A"});
    tree.insert({1, "B"});

    //act
    const auto result = tree.map<std::string>([](const std::string&) { return std::string{"X"}; });

    //assert
    EXPECT_EQ(result.get_size(), 2U);
    EXPECT_EQ(result.find(1).value, "X");
    EXPECT_EQ(result.find(2).value, "X");
}

TEST(AVLTreeHigherOrderFunctions, MapBuildsBalancedTree) {
    //prepare
    AVLTree<int> tree;
    for (int key : {2, 1, 3}) tree.insert(key);

    //act
    const auto result = tree.map([](int key) { return key < 3 ? 3 - key : key; });

    //assert
    EXPECT_EQ(result.get_height(), 2);
}

TEST(AVLTreeHigherOrderFunctions, MapLeavesInputValuesIntact) {
    //prepare
    AVLTree<int, std::string> tree;
    tree.insert({2, "A"});

    //act
    const auto result = tree.map<std::string>([](const std::string& value) { return value + "!"; });

    //assert
    EXPECT_EQ(tree.find(2).value, "A");
    EXPECT_EQ(result.find(2).value, "A!");
}

TEST(AVLTreeHigherOrderFunctions, WhereReturnsEmptyTreeForEmptyInput) {
    //prepare
    AVLTree<int> tree;

    //act
    const auto result = tree.where([](int) { return true; });

    //assert
    EXPECT_EQ(result.get_size(), 0U);
}

TEST(AVLTreeHigherOrderFunctions, WhereKeepsSingleMatchingNode) {
    //prepare
    AVLTree<int> tree;
    tree.insert(8);

    //act
    const auto result = tree.where([](int key) { return key % 2 == 0; });

    //assert
    EXPECT_EQ(result.get_size(), 1U);
    EXPECT_TRUE(result.contains(8));
}

TEST(AVLTreeHigherOrderFunctions, WhereReturnsEmptyTreeWhenNothingMatches) {
    //prepare
    AVLTree<int> tree;
    for (int key : {3, 1, 5}) tree.insert(key);

    //act
    const auto result = tree.where([](int key) { return key % 2 == 0; });

    //assert
    EXPECT_EQ(result.get_size(), 0U);
}

TEST(AVLTreeHigherOrderFunctions, WhereKeepsAllNodesWhenAllMatch) {
    //prepare
    AVLTree<int> tree;
    for (int key : {2, 1, 3}) tree.insert(key);

    //act
    const auto result = tree.where([](int key) { return key > 0; });

    //assert
    EXPECT_EQ(result.get_size(), 3U);
    EXPECT_TRUE(result.contains(1));
    EXPECT_TRUE(result.contains(2));
    EXPECT_TRUE(result.contains(3));
}

TEST(AVLTreeHigherOrderFunctions, WhereVisitsBothBranchesOfRejectedRoot) {
    //prepare
    AVLTree<int> tree;
    for (int key : {3, 2, 4, 5}) tree.insert(key);

    //act
    const auto result = tree.where([](int key) { return key % 2 == 0; });

    //assert
    EXPECT_EQ(result.get_size(), 2U);
    EXPECT_TRUE(result.contains(2));
    EXPECT_TRUE(result.contains(4));
    EXPECT_FALSE(result.contains(3));
}

TEST(AVLTreeHigherOrderFunctions, WhereBuildsBalancedTree) {
    //prepare
    AVLTree<int> tree;
    for (int key : {4, 2, 6, 1, 3, 5, 7}) tree.insert(key);

    //act
    const auto result = tree.where([](int key) { return key == 4 || key >= 6; });

    //assert
    EXPECT_EQ(result.get_height(), 2);
}

TEST(AVLTreeHigherOrderFunctions, WhereUsesDictionaryValueInPredicate) {
    //prepare
    AVLTree<int, std::string> tree;
    tree.insert({2, "A"});
    tree.insert({1, "B"});

    //act
    const auto result = tree.where([](const auto& entry) { return entry.value == "B"; });

    //assert
    EXPECT_EQ(result.get_size(), 1U);
    EXPECT_EQ(result.find(1).value, "B");
}

TEST(AVLTreeHigherOrderFunctions, WhereLeavesRejectedKeyInInput) {
    //prepare
    AVLTree<int> tree;
    for (int key : {2, 1, 3}) tree.insert(key);

    //act
    const auto result = tree.where([](int key) { return key > 1; });

    //assert
    EXPECT_TRUE(tree.contains(1));
    EXPECT_FALSE(result.contains(1));
}

TEST(AVLTreeHigherOrderFunctions, ReduceReturnsInitialValueForEmptyTree) {
    //prepare
    AVLTree<int> tree;

    //act
    const int result = tree.reduce<int>([](int key, int sum) { return key + sum; }, 7);

    //assert
    EXPECT_EQ(result, 7);
}

TEST(AVLTreeHigherOrderFunctions, ReduceAccumulatesOnlyKeyWithInitialValue) {
    //prepare
    AVLTree<int> tree;
    tree.insert(8);

    //act
    const int result = tree.reduce<int>([](int key, int sum) { return key + sum; }, 5);

    //assert
    EXPECT_EQ(result, 13);
}

TEST(AVLTreeHigherOrderFunctions, ReduceFollowsPreorderAfterRotation) {
    //prepare
    AVLTree<int> tree;
    for (int key : {1, 2, 3}) tree.insert(key);

    //act
    const int result = tree.reduce<int>([](int key, int order) { return order * 10 + key; }, 0);

    //assert
    EXPECT_EQ(result, 213);
}

TEST(AVLTreeHigherOrderFunctions, ReduceContinuesWithRightBranchAfterLeftSubtree) {
    //prepare
    AVLTree<int> tree;
    for (int key : {4, 2, 6, 1, 3}) tree.insert(key);

    //act
    const int result = tree.reduce<int>([](int key, int order) { return order * 10 + key; }, 0);

    //assert
    EXPECT_EQ(result, 42136);
}

TEST(AVLTreeHigherOrderFunctions, ReduceUsesDictionaryValues) {
    //prepare
    AVLTree<int, std::string> tree;
    tree.insert({2, "A"});
    tree.insert({1, "B"});

    //act
    const auto result = tree.reduce<std::string>([](const auto& entry, std::string text) {
        return text + entry.value;
    }, std::string{"X"});

    //assert
    EXPECT_EQ(result, "XAB");
}

TEST(AVLTreeHigherOrderFunctions, ReduceSupportsAccumulatorOfDifferentType) {
    //prepare
    AVLTree<int> tree;
    for (int key : {2, 1, 3}) tree.insert(key);

    //act
    const auto result = tree.reduce<std::vector<int>>([](int value, std::vector<int> values) {
        values.push_back(value);
        return values;
    }, std::vector<int>{9});

    //assert
    EXPECT_EQ(result, (std::vector<int>{9, 2, 1, 3}));
}

TEST(AVLTreeHigherOrderFunctions, CallbacksInvalidateTraversalAndKeepSourceChanges) {
    AVLTree<int> tree;
    tree.insert(1);

    EXPECT_THROW(tree.map([&tree](int key) {
        tree.delete_node(key);
        return key;
    }), std::logic_error);
    EXPECT_FALSE(tree.contains(1));

    tree.insert(2);
    EXPECT_THROW(tree.where([&tree](int) { return tree.insert(3); }), std::logic_error);
    EXPECT_TRUE(tree.contains(3));

    EXPECT_THROW(tree.reduce<int>([&tree](int key, int sum) {
        tree.delete_node(key);
        return sum + key;
    }, 0), std::logic_error);
    EXPECT_FALSE(tree.contains(2));
    EXPECT_TRUE(tree.contains(3));
}

TEST(AVLTreeHigherOrderFunctions, CopyAndBorrowHaveDifferentLifetimes) {
    AVLTree<int, std::string> source;
    source.insert({7, "A"});
    const auto copy = source.map<std::string>([](const std::string& value) { return value; });
    const auto borrowed = source.map<const std::string&>(
        [](const std::string& value) -> const std::string& { return value; });

    source.find_value(7) = "B";

    EXPECT_EQ(copy.find(7).value, "A");
    EXPECT_EQ(borrowed.find(7).value, "B");
}
