#include "binary_search_tree.h"
#include "utils.h"

#include <gtest/gtest.h>

#include <stdexcept>
#include <string>
#include <string_view>

TEST(BinarySearchTreeOperations, ReduceEmptyTree) {
    // prepare
    BinarySearchTree<int> tree;

    // act
    const auto result = tree.reduce([](int value, int sum) { return value + sum; }, 7);

    // assert
    EXPECT_EQ(result, 7);
}

TEST(BinarySearchTreeOperations, ReduceFollowsPreorder) {
    // prepare
    BinarySearchTree<int> tree;
    for (int key : {2, 1, 3}) tree.insert(key);

    // act
    const auto result = tree.reduce([](int value, std::string acc) { return acc + std::to_string(value); }, std::string{});

    // assert
    EXPECT_EQ(result, "213");
}

TEST(BinarySearchTreeOperations, ReduceDictionaryEntries) {
    // prepare
    BinarySearchTree<int, std::string> tree;
    tree.insert({2, "A"});
    tree.insert({1, "B"});

    // act
    const auto result = tree.reduce([](const auto& entry, std::string acc) { return acc + entry.value; }, std::string{});

    // assert
    EXPECT_EQ(result, "AB");
}

TEST(BinarySearchTreeOperations, WhereEmptyTree) {
    // prepare
    BinarySearchTree<int> tree;

    // act
    const auto result = tree.where([](int value) { return value % 2 == 0; });

    // assert
    EXPECT_EQ(result.get_size(), 0U);
}

TEST(BinarySearchTreeOperations, WhereVisitsChildrenOfRejectedRoot) {
    // prepare
    BinarySearchTree<int> tree;
    for (int key : {3, 2, 4, 5}) tree.insert(key);

    // act
    const auto result = tree.where([](int value) { return value % 2 == 0; });

    // assert
    EXPECT_EQ(result.get_size(), 2U);
    EXPECT_TRUE(result.contains(2));
    EXPECT_TRUE(result.contains(4));
    EXPECT_FALSE(result.contains(3));
}

TEST(BinarySearchTreeOperations, WhereWithoutMatches) {
    // prepare
    BinarySearchTree<int> tree;
    for (int key : {1, 3, 5}) tree.insert(key);

    // act
    const auto result = tree.where([](int value) { return value % 2 == 0; });

    // assert
    EXPECT_EQ(result.get_size(), 0U);
}

TEST(BinarySearchTreeOperations, WhereDictionaryUsesFullEntry) {
    // prepare
    BinarySearchTree<int, std::string> tree;
    tree.insert({2, "A"});
    tree.insert({1, "B"});

    // act
    const auto result = tree.where([](const auto& entry) { return entry.value == "B"; });

    // assert
    EXPECT_EQ(result.get_size(), 1U);
    EXPECT_EQ(result.find(1).value, "B");
}

TEST(BinarySearchTreeOperations, MapEmptyTree) {
    // prepare
    BinarySearchTree<int> tree;

    // act
    const auto result = tree.map([](int value) { return value * 2; });

    // assert
    EXPECT_EQ(result.get_size(), 0U);
}

TEST(BinarySearchTreeOperations, MapReordersTransformedKeys) {
    // prepare
    BinarySearchTree<int> tree;
    for (int key : {2, 1, 3}) tree.insert(key);
    const auto encode = [](int value) { return std::to_string(value); };

    // act
    const auto result = tree.map([](int value) { return -value; });

    // assert
    EXPECT_EQ(result.to_string(encode), "2:-22:-3##2:-1##");
    EXPECT_TRUE(tree.contains(3));
}

TEST(BinarySearchTreeOperations, MapKeepsFirstEquivalentResult) {
    // prepare
    BinarySearchTree<int> tree;
    for (int key : {2, 1, 3}) tree.insert(key);

    // act
    const auto result = tree.map([](int) { return 9; });

    // assert
    EXPECT_EQ(result.get_size(), 1U);
    EXPECT_TRUE(result.contains(9));
}

TEST(BinarySearchTreeOperations, MapTransformsDictionaryEntriesAndKeepsFirstCollision) {
    // prepare
    BinarySearchTree<int, std::string> tree;
    tree.insert({2, "A"});
    tree.insert({1, "B"});

    // act
    const auto result = tree.map([](const auto& entry) {
        return KeyValue<int, std::string>{1, entry.value + "!"};
    });

    // assert
    EXPECT_EQ(result.get_size(), 1U);
    EXPECT_EQ(result.find(1).value, "A!");
}

TEST(BinarySearchTreeOperations, ToStringEmptyTree) {
    // prepare
    BinarySearchTree<int> tree;
    const auto encode = [](int value) { return std::to_string(value); };

    // act
    const auto result = tree.to_string(encode);

    // assert
    EXPECT_EQ(result, "#");
}

TEST(BinarySearchTreeOperations, ToStringPreservesLeftBranch) {
    // prepare
    BinarySearchTree<int> tree;
    tree.insert(2);
    tree.insert(1);
    const auto encode = [](int value) { return std::to_string(value); };

    // act
    const auto result = tree.to_string(encode);

    // assert
    EXPECT_EQ(result, "1:21:1###");
}

TEST(BinarySearchTreeOperations, ToStringPreservesRightBranch) {
    // prepare
    BinarySearchTree<int> tree;
    tree.insert(2);
    tree.insert(3);
    const auto encode = [](int value) { return std::to_string(value); };

    // act
    const auto result = tree.to_string(encode);

    // assert
    EXPECT_EQ(result, "1:2#1:3##");
}

TEST(BinarySearchTreeOperations, ToStringPreservesDelimiterBytes) {
    // prepare
    BinarySearchTree<std::string> tree;
    tree.insert(":#");
    const auto encode = [](const std::string& value) { return value; };

    // act
    const auto result = tree.to_string(encode);

    // assert
    EXPECT_EQ(result, "2::###");
}

TEST(BinarySearchTreeOperations, FromStringEmptyTree) {
    // prepare
    const std::string text = "#";

    // act
    const auto tree = BinarySearchTree<int>::from_string(text, parse_integer<int>);

    // assert
    EXPECT_EQ(tree.get_size(), 0U);
}

TEST(BinarySearchTreeOperations, FromStringRestoresTreeShape) {
    // prepare
    const std::string text = "1:21:1##1:3##";
    const auto encode = [](int value) { return std::to_string(value); };

    // act
    const auto tree = BinarySearchTree<int>::from_string(text, parse_integer<int>);

    // assert
    EXPECT_EQ(tree.get_size(), 3U);
    EXPECT_EQ(tree.to_string(encode), text);
}

TEST(BinarySearchTreeOperations, FromStringRestoresEmbeddedNullByte) {
    // prepare
    const std::string text = std::string("2:z\0##", 6);
    const auto decode = [](std::string_view value) { return std::string(value); };

    // act
    const auto tree = BinarySearchTree<std::string>::from_string(text, decode);

    // assert
    EXPECT_TRUE(tree.contains(std::string("z\0", 2)));
}

TEST(BinarySearchTreeOperations, FromStringRestoresDictionaryValue) {
    // prepare
    const std::string text = "4:42:A##";
    const auto decode = [](std::string_view value) {
        return KeyValue<int, std::string>{parse_integer<int>(value.substr(0, 2)), std::string(value.substr(3))};
    };

    // act
    const auto tree = BinarySearchTree<int, std::string>::from_string(text, decode);

    // assert
    EXPECT_EQ(tree.find(42).value, "A");
}

TEST(BinarySearchTreeOperations, FromStringRejectsEmptyInput) {
    // prepare
    const std::string text = "";

    // act
    bool threw = false;
    try { (void)BinarySearchTree<int>::from_string(text, parse_integer<int>); }
    catch (const std::invalid_argument&) { threw = true; }

    // assert
    EXPECT_TRUE(threw);
}

TEST(BinarySearchTreeOperations, FromStringRejectsIncompleteTree) {
    // prepare
    const std::string text = "1:2#";

    // act
    bool threw = false;
    try { (void)BinarySearchTree<int>::from_string(text, parse_integer<int>); }
    catch (const std::invalid_argument&) { threw = true; }

    // assert
    EXPECT_TRUE(threw);
}

TEST(BinarySearchTreeOperations, FromStringRejectsTrailingData) {
    // prepare
    const std::string text = "##";

    // act
    bool threw = false;
    try { (void)BinarySearchTree<int>::from_string(text, parse_integer<int>); }
    catch (const std::invalid_argument&) { threw = true; }

    // assert
    EXPECT_TRUE(threw);
}

TEST(BinarySearchTreeOperations, FromStringRejectsOversizedPayload) {
    // prepare
    const std::string text = "3:x";

    // act
    bool threw = false;
    try { (void)BinarySearchTree<int>::from_string(text, parse_integer<int>); }
    catch (const std::invalid_argument&) { threw = true; }

    // assert
    EXPECT_TRUE(threw);
}

TEST(BinarySearchTreeOperations, FromStringRejectsInvalidLength) {
    // prepare
    const std::string text = "1x:2##";

    // act
    bool threw = false;
    try { (void)BinarySearchTree<int>::from_string(text, parse_integer<int>); }
    catch (const std::invalid_argument&) { threw = true; }

    // assert
    EXPECT_TRUE(threw);
}

TEST(BinarySearchTreeOperations, FromStringRejectsLengthOverflow) {
    // prepare
    const std::string text = "999999999999999999999999999999999999:x##";

    // act
    bool threw = false;
    try { (void)BinarySearchTree<int>::from_string(text, parse_integer<int>); }
    catch (const std::invalid_argument&) { threw = true; }

    // assert
    EXPECT_TRUE(threw);
}

TEST(BinarySearchTreeOperations, FromStringRejectsInvalidNumber) {
    // prepare
    const std::string text = "1:x##";

    // act
    bool threw = false;
    try { (void)BinarySearchTree<int>::from_string(text, parse_integer<int>); }
    catch (const std::invalid_argument&) { threw = true; }

    // assert
    EXPECT_TRUE(threw);
}

TEST(BinarySearchTreeOperations, FromStringRejectsDuplicateLeftKey) {
    // prepare
    const std::string text = "1:21:2###";

    // act
    bool threw = false;
    try { (void)BinarySearchTree<int>::from_string(text, parse_integer<int>); }
    catch (const std::invalid_argument&) { threw = true; }

    // assert
    EXPECT_TRUE(threw);
}

TEST(BinarySearchTreeOperations, FromStringRejectsDuplicateRightKey) {
    // prepare
    const std::string text = "1:2#1:2##";

    // act
    bool threw = false;
    try { (void)BinarySearchTree<int>::from_string(text, parse_integer<int>); }
    catch (const std::invalid_argument&) { threw = true; }

    // assert
    EXPECT_TRUE(threw);
}

TEST(BinarySearchTreeOperations, FromStringRejectsAncestorLowerBoundViolation) {
    // prepare
    const std::string text = "1:2#1:41:1###";

    // act
    bool threw = false;
    try { (void)BinarySearchTree<int>::from_string(text, parse_integer<int>); }
    catch (const std::invalid_argument&) { threw = true; }

    // assert
    EXPECT_TRUE(threw);
}

TEST(BinarySearchTreeOperations, FromStringRejectsAncestorUpperBoundViolation) {
    // prepare
    const std::string text = "1:21:1#1:3###";

    // act
    bool threw = false;
    try { (void)BinarySearchTree<int>::from_string(text, parse_integer<int>); }
    catch (const std::invalid_argument&) { threw = true; }

    // assert
    EXPECT_TRUE(threw);
}

TEST(BinarySearchTreeOperations, FromStringRestoresDeepTree) {
    // prepare
    constexpr int depth = 50'000;
    std::string text;
    for (int value = depth; value > 0; --value) {
        const auto key = std::to_string(value);
        text += std::to_string(key.size()) + ':' + key;
    }
    text.append(depth + 1, '#');

    // act
    const auto tree = BinarySearchTree<int>::from_string(text, parse_integer<int>);

    // assert
    EXPECT_EQ(tree.get_size(), static_cast<std::size_t>(depth));
    EXPECT_TRUE(tree.contains(1));
}

