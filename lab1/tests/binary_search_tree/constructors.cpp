#include "avl_tree.h"

#include <gtest/gtest.h>

#include <memory>
#include <string>
#include <utility>

template <class T>
concept ValidTreeKey = requires { typename AVLTree<T>; };

static_assert(ValidTreeKey<int>);
static_assert(ValidTreeKey<std::string>);
static_assert(!ValidTreeKey<int&>);
static_assert(!ValidTreeKey<const int&>);
static_assert(!ValidTreeKey<int&&>);

TEST(AVLTreeConstructors, DefaultConstructorCreatesEmptyKeyTree) {
    //prepare

    //act
    AVLTree<int> tree;

    //assert
    EXPECT_EQ(tree.get_size(), 0U);
}

TEST(AVLTreeConstructors, DefaultConstructorCreatesEmptyDictionary) {
    //prepare

    //act
    AVLTree<int, std::string> tree;

    //assert
    EXPECT_EQ(tree.get_size(), 0U);
}

TEST(AVLTreeConstructors, MoveConstructorAcceptsEmptyTree) {
    //prepare
    AVLTree<int> source;

    //act
    AVLTree<int> tree(std::move(source));

    //assert
    EXPECT_EQ(tree.get_size(), 0U);
}

TEST(AVLTreeConstructors, MoveConstructorTransfersKeys) {
    //prepare
    AVLTree<int> source;
    source.insert(8);
    source.insert(3);

    //act
    AVLTree<int> tree(std::move(source));

    //assert
    EXPECT_TRUE(tree.contains(8));
    EXPECT_TRUE(tree.contains(3));
}

TEST(AVLTreeConstructors, MoveConstructorTransfersSize) {
    //prepare
    AVLTree<int> source;
    source.insert(8);
    source.insert(3);

    //act
    AVLTree<int> tree(std::move(source));

    //assert
    EXPECT_EQ(tree.get_size(), 2U);
}

TEST(AVLTreeConstructors, MoveConstructorLeavesSourceEmpty) {
    //prepare
    AVLTree<int> source;
    source.insert(8);
    source.insert(3);

    //act
    AVLTree<int> tree(std::move(source));

    //assert
    EXPECT_EQ(source.get_size(), 0U);
    EXPECT_FALSE(source.contains(8));
}

TEST(AVLTreeConstructors, MoveConstructorTransfersDictionaryEntry) {
    //prepare
    AVLTree<int, std::string> source;
    source.insert({7, "Анна"});
    const auto* entry = &source.find(7);

    //act
    AVLTree<int, std::string> tree(std::move(source));

    //assert
    EXPECT_EQ(&tree.find(7), entry);
    EXPECT_EQ(tree.find(7).value, "Анна");
}

TEST(AVLTreeConstructors, MoveConstructorPreservesHeight) {
    //prepare
    AVLTree<int> source;
    for (int key : {4, 2, 6, 5}) source.insert(key);

    //act
    AVLTree<int> tree(std::move(source));

    //assert
    EXPECT_EQ(tree.get_height(), 3);
}

TEST(AVLTreeConstructors, DestructorReleasesRootValue) {
    //prepare
    auto tree = std::make_unique<AVLTree<int, std::shared_ptr<int>>>();
    tree->insert({4, std::make_shared<int>(40)});
    const std::weak_ptr<int> value = tree->find(4).value;

    //act
    tree.reset();

    //assert
    EXPECT_TRUE(value.expired());
}

TEST(AVLTreeConstructors, DestructorReleasesLeftChildValue) {
    //prepare
    auto tree = std::make_unique<AVLTree<int, std::shared_ptr<int>>>();
    tree->insert({4, nullptr});
    tree->insert({2, std::make_shared<int>(20)});
    const std::weak_ptr<int> value = tree->find(2).value;

    //act
    tree.reset();

    //assert
    EXPECT_TRUE(value.expired());
}

TEST(AVLTreeConstructors, DestructorReleasesRightChildValue) {
    //prepare
    auto tree = std::make_unique<AVLTree<int, std::shared_ptr<int>>>();
    tree->insert({4, nullptr});
    tree->insert({6, std::make_shared<int>(60)});
    const std::weak_ptr<int> value = tree->find(6).value;

    //act
    tree.reset();

    //assert
    EXPECT_TRUE(value.expired());
}

TEST(AVLTreeConstructors, DestructorReleasesInnerGrandchildValue) {
    //prepare
    auto tree = std::make_unique<AVLTree<int, std::shared_ptr<int>>>();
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
