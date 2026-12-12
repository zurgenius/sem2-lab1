#include "binary_search_tree.h"

#include <gtest/gtest.h>

#include <memory>
#include <string>
#include <utility>

TEST(BinarySearchTreeConstructors, DefaultConstructorCreatesEmptyKeyTree) {
    //prepare

    //act
    BinarySearchTree<int> tree;

    //assert
    EXPECT_EQ(tree.get_size(), 0U);
}

TEST(BinarySearchTreeConstructors, DefaultConstructorCreatesEmptyDictionary) {
    //prepare

    //act
    BinarySearchTree<int, std::string> tree;

    //assert
    EXPECT_EQ(tree.get_size(), 0U);
}

TEST(BinarySearchTreeConstructors, MoveConstructorAcceptsEmptyTree) {
    //prepare
    BinarySearchTree<int> source;

    //act
    BinarySearchTree<int> tree(std::move(source));

    //assert
    EXPECT_EQ(tree.get_size(), 0U);
}

TEST(BinarySearchTreeConstructors, MoveConstructorTransfersKeys) {
    //prepare
    BinarySearchTree<int> source;
    source.insert(8);
    source.insert(3);

    //act
    BinarySearchTree<int> tree(std::move(source));

    //assert
    EXPECT_TRUE(tree.contains(8));
    EXPECT_TRUE(tree.contains(3));
}

TEST(BinarySearchTreeConstructors, MoveConstructorTransfersSize) {
    //prepare
    BinarySearchTree<int> source;
    source.insert(8);
    source.insert(3);

    //act
    BinarySearchTree<int> tree(std::move(source));

    //assert
    EXPECT_EQ(tree.get_size(), 2U);
}

TEST(BinarySearchTreeConstructors, MoveConstructorLeavesSourceEmpty) {
    //prepare
    BinarySearchTree<int> source;
    source.insert(8);
    source.insert(3);

    //act
    BinarySearchTree<int> tree(std::move(source));

    //assert
    EXPECT_EQ(source.get_size(), 0U);
    EXPECT_FALSE(source.contains(8));
}

TEST(BinarySearchTreeConstructors, MoveConstructorTransfersDictionaryEntry) {
    //prepare
    BinarySearchTree<int, std::string> source;
    source.insert({7, "Анна"});
    const auto* entry = &source.find(7);

    //act
    BinarySearchTree<int, std::string> tree(std::move(source));

    //assert
    EXPECT_EQ(&tree.find(7), entry);
    EXPECT_EQ(tree.find(7).value, "Анна");
}

TEST(BinarySearchTreeConstructors, MoveConstructorPreservesHeight) {
    //prepare
    BinarySearchTree<int> source;
    for (int key : {4, 2, 6, 5}) source.insert(key);

    //act
    BinarySearchTree<int> tree(std::move(source));

    //assert
    EXPECT_EQ(tree.get_height(), 3);
}

TEST(BinarySearchTreeConstructors, DestructorReleasesRootValue) {
    //prepare
    auto tree = std::make_unique<BinarySearchTree<int, std::shared_ptr<int>>>();
    tree->insert({4, std::make_shared<int>(40)});
    const std::weak_ptr<int> value = tree->find(4).value;

    //act
    tree.reset();

    //assert
    EXPECT_TRUE(value.expired());
}

TEST(BinarySearchTreeConstructors, DestructorReleasesLeftChildValue) {
    //prepare
    auto tree = std::make_unique<BinarySearchTree<int, std::shared_ptr<int>>>();
    tree->insert({4, nullptr});
    tree->insert({2, std::make_shared<int>(20)});
    const std::weak_ptr<int> value = tree->find(2).value;

    //act
    tree.reset();

    //assert
    EXPECT_TRUE(value.expired());
}

TEST(BinarySearchTreeConstructors, DestructorReleasesRightChildValue) {
    //prepare
    auto tree = std::make_unique<BinarySearchTree<int, std::shared_ptr<int>>>();
    tree->insert({4, nullptr});
    tree->insert({6, std::make_shared<int>(60)});
    const std::weak_ptr<int> value = tree->find(6).value;

    //act
    tree.reset();

    //assert
    EXPECT_TRUE(value.expired());
}

TEST(BinarySearchTreeConstructors, DestructorReleasesInnerGrandchildValue) {
    //prepare
    auto tree = std::make_unique<BinarySearchTree<int, std::shared_ptr<int>>>();
    tree->insert({4, nullptr});
    tree->insert({2, nullptr});
    tree->insert({6, nullptr});
    tree->insert({3, std::make_shared<int>(30)});
    const std::weak_ptr<int> value = tree->find(3).value;

    //act
    tree.reset();

    //assert
    EXPECT_TRUE(value.expired());
}
