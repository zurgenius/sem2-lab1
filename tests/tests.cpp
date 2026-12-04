#include "binary_search_tree.h"

#include <gtest/gtest.h>

#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

TEST(BinarySearchTree, ConstructorCreatesEmptyTree) {
    // prepare

    // act
    BinarySearchTree<int> tree;

    // assert
    EXPECT_EQ(tree.get_size(), 0U);
}

TEST(BinarySearchTree, MoveConstructorTransfersNodes) {
    // prepare
    BinarySearchTree<int> tree;
    tree.insert(8);
    tree.insert(3);

    // act
    BinarySearchTree<int> moved(std::move(tree));

    // assert
    EXPECT_EQ(moved.get_size(), 2U);
    EXPECT_TRUE(moved.contains(8));
    EXPECT_TRUE(moved.contains(3));
    EXPECT_EQ(tree.get_size(), 0U);
}

TEST(BinarySearchTree, MoveConstructorTransfersEmptyTree) {
    // prepare
    BinarySearchTree<int> tree;

    // act
    BinarySearchTree<int> moved(std::move(tree));

    // assert
    EXPECT_EQ(moved.get_size(), 0U);
    EXPECT_EQ(tree.get_size(), 0U);
}

TEST(BinarySearchTree, DestructorReleasesRootValue) {
    // prepare
    auto tree = std::make_unique<BinarySearchTree<int, std::shared_ptr<int>>>();
    auto value = std::make_shared<int>(42);
    std::weak_ptr<int> observer = value;
    tree->insert({1, value});
    value.reset();

    // act
    tree.reset();

    // assert
    EXPECT_TRUE(observer.expired());
}

TEST(BinarySearchTree, DestructorReleasesChildValue) {
    // prepare
    auto tree = std::make_unique<BinarySearchTree<int, std::shared_ptr<int>>>();
    auto value = std::make_shared<int>(42);
    std::weak_ptr<int> observer = value;
    tree->insert({2, nullptr});
    tree->insert({1, value});
    value.reset();

    // act
    tree.reset();

    // assert
    EXPECT_TRUE(observer.expired());
}

TEST(BinarySearchTree, InsertIntoEmptyTree) {
    // prepare
    BinarySearchTree<int> tree;

    // act
    const bool inserted = tree.insert(8);

    // assert
    EXPECT_TRUE(inserted);
    EXPECT_EQ(tree.get_size(), 1U);
    EXPECT_TRUE(tree.contains(8));
}

TEST(BinarySearchTree, InsertLeftChild) {
    // prepare
    BinarySearchTree<int> tree;
    tree.insert(8);

    // act
    const bool inserted = tree.insert(3);

    // assert
    EXPECT_TRUE(inserted);
    EXPECT_TRUE(tree.contains(3));
    EXPECT_EQ(tree.get_size(), 2U);
}

TEST(BinarySearchTree, InsertRightChild) {
    // prepare
    BinarySearchTree<int> tree;
    tree.insert(8);

    // act
    const bool inserted = tree.insert(12);

    // assert
    EXPECT_TRUE(inserted);
    EXPECT_TRUE(tree.contains(12));
    EXPECT_EQ(tree.get_size(), 2U);
}

TEST(BinarySearchTree, InsertDuplicateLeavesTreeUnchanged) {
    // prepare
    BinarySearchTree<int> tree;
    tree.insert(8);

    // act
    const bool inserted = tree.insert(8);

    // assert
    EXPECT_FALSE(inserted);
    EXPECT_EQ(tree.get_size(), 1U);
}

TEST(BinarySearchTree, InsertDictionaryEntryWithUncomparableValue) {
    // prepare
    struct Student { std::string name; };
    BinarySearchTree<int, Student> tree;

    // act
    const bool inserted = tree.insert({42, {"Анна"}});

    // assert
    EXPECT_TRUE(inserted);
    EXPECT_EQ(tree.find(42).value.name, "Анна");
}

TEST(BinarySearchTree, InsertDuplicateDictionaryKeyKeepsValue) {
    // prepare
    BinarySearchTree<int, std::string> tree;
    tree.insert({42, "Анна"});

    // act
    const bool inserted = tree.insert({42, "Борис"});

    // assert
    EXPECT_FALSE(inserted);
    EXPECT_EQ(tree.find(42).value, "Анна");
    EXPECT_EQ(tree.get_size(), 1U);
}

TEST(BinarySearchTree, ContainsOnEmptyTree) {
    // prepare
    BinarySearchTree<int> tree;

    // act
    const bool found = tree.contains(8);

    // assert
    EXPECT_FALSE(found);
}

TEST(BinarySearchTree, ContainsFindsDeepKey) {
    // prepare
    BinarySearchTree<int> tree;
    for (int key : {8, 3, 6}) tree.insert(key);

    // act
    const bool found = tree.contains(6);

    // assert
    EXPECT_TRUE(found);
}

TEST(BinarySearchTree, ContainsReturnsFalseForMissingKey) {
    // prepare
    BinarySearchTree<int> tree;
    for (int key : {8, 3, 6}) tree.insert(key);

    // act
    const bool found = tree.contains(7);

    // assert
    EXPECT_FALSE(found);
}

TEST(BinarySearchTree, EraseFromEmptyTree) {
    // prepare
    BinarySearchTree<int> tree;

    // act
    const bool erased = tree.erase(8);

    // assert
    EXPECT_FALSE(erased);
    EXPECT_EQ(tree.get_size(), 0U);
}

TEST(BinarySearchTree, EraseMissingKeyKeepsTree) {
    // prepare
    BinarySearchTree<int> tree;
    tree.insert(8);

    // act
    const bool erased = tree.erase(3);

    // assert
    EXPECT_FALSE(erased);
    EXPECT_TRUE(tree.contains(8));
    EXPECT_EQ(tree.get_size(), 1U);
}

TEST(BinarySearchTree, EraseLeaf) {
    // prepare
    BinarySearchTree<int> tree;
    tree.insert(8);
    tree.insert(3);

    // act
    const bool erased = tree.erase(3);

    // assert
    EXPECT_TRUE(erased);
    EXPECT_FALSE(tree.contains(3));
    EXPECT_TRUE(tree.contains(8));
    EXPECT_EQ(tree.get_size(), 1U);
}

TEST(BinarySearchTree, EraseRootWithOnlyLeftChild) {
    // prepare
    BinarySearchTree<int> tree;
    tree.insert(8);
    tree.insert(3);

    // act
    const bool erased = tree.erase(8);

    // assert
    EXPECT_TRUE(erased);
    EXPECT_TRUE(tree.contains(3));
    EXPECT_FALSE(tree.contains(8));
    EXPECT_EQ(tree.get_size(), 1U);
}

TEST(BinarySearchTree, EraseRootWithOnlyRightChild) {
    // prepare
    BinarySearchTree<int> tree;
    tree.insert(8);
    tree.insert(12);

    // act
    const bool erased = tree.erase(8);

    // assert
    EXPECT_TRUE(erased);
    EXPECT_TRUE(tree.contains(12));
    EXPECT_FALSE(tree.contains(8));
    EXPECT_EQ(tree.get_size(), 1U);
}

TEST(BinarySearchTree, EraseRootWithImmediateSuccessor) {
    // prepare
    BinarySearchTree<int> tree;
    for (int key : {8, 3, 12, 14}) tree.insert(key);

    // act
    const bool erased = tree.erase(8);

    // assert
    EXPECT_TRUE(erased);
    EXPECT_FALSE(tree.contains(8));
    EXPECT_TRUE(tree.contains(3));
    EXPECT_TRUE(tree.contains(12));
    EXPECT_TRUE(tree.contains(14));
    EXPECT_EQ(tree.get_size(), 3U);
}

TEST(BinarySearchTree, EraseRootWithDeepSuccessorAndChild) {
    // prepare
    BinarySearchTree<int> tree;
    for (int key : {8, 3, 20, 12, 13}) tree.insert(key);

    // act
    const bool erased = tree.erase(8);

    // assert
    EXPECT_TRUE(erased);
    EXPECT_FALSE(tree.contains(8));
    EXPECT_TRUE(tree.contains(3));
    EXPECT_TRUE(tree.contains(12));
    EXPECT_TRUE(tree.contains(13));
    EXPECT_TRUE(tree.contains(20));
    EXPECT_EQ(tree.get_size(), 4U);
}

TEST(BinarySearchTree, EraseDictionaryEntryByKey) {
    // prepare
    BinarySearchTree<int, std::string> tree;
    tree.insert({42, "Анна"});

    // act
    const bool erased = tree.erase(42);

    // assert
    EXPECT_TRUE(erased);
    EXPECT_FALSE(tree.contains(42));
}

TEST(BinarySearchTree, FindExistingKey) {
    // prepare
    BinarySearchTree<int> tree;
    tree.insert(8);

    // act
    const int& found = tree.find(8);

    // assert
    EXPECT_EQ(found, 8);
}

TEST(BinarySearchTree, FindMissingKeyThrows) {
    // prepare
    BinarySearchTree<int> tree;
    tree.insert(8);

    // act
    bool threw = false;
    try { (void)tree.find(3); } catch (const std::out_of_range&) { threw = true; }

    // assert
    EXPECT_TRUE(threw);
}

TEST(BinarySearchTree, FindDictionaryEntry) {
    // prepare
    BinarySearchTree<int, std::string> tree;
    tree.insert({42, "Анна"});

    // act
    const auto& found = tree.find(42);

    // assert
    EXPECT_EQ(found.key, 42);
    EXPECT_EQ(found.value, "Анна");
}

TEST(BinarySearchTree, FindValueAllowsChangingMappedValue) {
    // prepare
    BinarySearchTree<int, std::string> tree;
    tree.insert({42, "Анна"});

    // act
    tree.find_value(42) = "Мария";

    // assert
    EXPECT_EQ(tree.find(42).value, "Мария");
}

TEST(BinarySearchTree, FindValueMissingKeyThrows) {
    // prepare
    BinarySearchTree<int, std::string> tree;

    // act
    bool threw = false;
    try { (void)tree.find_value(42); } catch (const std::out_of_range&) { threw = true; }

    // assert
    EXPECT_TRUE(threw);
}

TEST(BinarySearchTree, GetSizeOfEmptyTree) {
    // prepare
    BinarySearchTree<int> tree;

    // act
    const auto size = tree.get_size();

    // assert
    EXPECT_EQ(size, 0U);
}

TEST(BinarySearchTree, GetSizeOfPopulatedTree) {
    // prepare
    BinarySearchTree<int> tree;
    for (int key : {8, 3, 12}) tree.insert(key);

    // act
    const auto size = tree.get_size();

    // assert
    EXPECT_EQ(size, 3U);
}

