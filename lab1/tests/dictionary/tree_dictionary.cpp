#include "tree_dictionary.h"

#include <gtest/gtest.h>

#include <cstddef>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

TEST(TreeDictionary, GetCountReturnsZeroForEmptyDictionary) {
    //prepare
    TreeDictionary<int, std::string> dictionary;

    //act
    const std::size_t count = dictionary.GetCount();

    //assert
    EXPECT_EQ(count, 0U);
}

TEST(TreeDictionary, GetCountCountsDistinctKeys) {
    //prepare
    TreeDictionary<int, std::string> dictionary;
    dictionary.Add(1, "Анна");
    dictionary.Add(2, "Борис");

    //act
    const std::size_t count = dictionary.GetCount();

    //assert
    EXPECT_EQ(count, 2U);
}

TEST(TreeDictionary, GetCountCountsAListAsOneEntry) {
    //prepare
    TreeDictionary<int, std::vector<int>> dictionary;
    dictionary.Add(7, {42, 87, 103});

    //act
    const std::size_t count = dictionary.GetCount();

    //assert
    EXPECT_EQ(count, 1U);
}

TEST(TreeDictionary, GetCountCountsEntriesAfterRemoval) {
    //prepare
    TreeDictionary<int, std::string> dictionary;
    dictionary.Add(1, "Анна");
    dictionary.Add(2, "Борис");
    dictionary.Remove(1);

    //act
    const std::size_t count = dictionary.GetCount();

    //assert
    EXPECT_EQ(count, 1U);
}

TEST(TreeDictionary, GetCapacityReturnsSizeLimitForEmptyDictionary) {
    //prepare
    TreeDictionary<int, std::string> dictionary;

    //act
    const std::size_t capacity = dictionary.GetCapacity();

    //assert
    EXPECT_EQ(capacity, std::numeric_limits<std::size_t>::max());
}

TEST(TreeDictionary, GetCapacityReturnsSameLimitAfterAdditions) {
    //prepare
    TreeDictionary<int, std::string> dictionary;
    const std::size_t initial_capacity = dictionary.GetCapacity();
    dictionary.Add(1, "Анна");
    dictionary.Add(2, "Борис");

    //act
    const std::size_t capacity = dictionary.GetCapacity();

    //assert
    EXPECT_EQ(capacity, initial_capacity);
}

TEST(TreeDictionary, ContainsKeyReturnsFalseForEmptyDictionary) {
    //prepare
    TreeDictionary<int, std::string> dictionary;

    //act
    const bool found = dictionary.ContainsKey(1);

    //assert
    EXPECT_FALSE(found);
}

TEST(TreeDictionary, ContainsKeyFindsKeyThroughInterface) {
    //prepare
    TreeDictionary<int, std::string> storage;
    storage.Add(7, "Анна");
    const IDictionary<int, std::string>& dictionary = storage;

    //act
    const bool found = dictionary.ContainsKey(7);

    //assert
    EXPECT_TRUE(found);
}

TEST(TreeDictionary, ContainsKeyReturnsFalseForMissingKey) {
    //prepare
    TreeDictionary<int, std::string> dictionary;
    dictionary.Add(1, "Анна");
    dictionary.Add(3, "Борис");

    //act
    const bool found = dictionary.ContainsKey(2);

    //assert
    EXPECT_FALSE(found);
}

TEST(TreeDictionary, AddStoresFirstEntryThroughInterface) {
    //prepare
    TreeDictionary<int, std::string> storage;
    IDictionary<int, std::string>& dictionary = storage;

    //act
    dictionary.Add(7, "Анна");

    //assert
    EXPECT_EQ(dictionary.Get(7), "Анна");
    EXPECT_EQ(dictionary.GetCount(), 1U);
}

TEST(TreeDictionary, AddKeepsEarlierEntryWhenAddingSecondKey) {
    //prepare
    TreeDictionary<int, std::string> dictionary;
    dictionary.Add(1, "Анна");

    //act
    dictionary.Add(2, "Борис");

    //assert
    EXPECT_EQ(dictionary.Get(1), "Анна");
    EXPECT_EQ(dictionary.Get(2), "Борис");
}

TEST(TreeDictionary, AddRejectsDuplicateAndPreservesValue) {
    //prepare
    TreeDictionary<int, std::string> dictionary;
    dictionary.Add(1, "Анна");
    bool threw = false;

    //act
    try {
        dictionary.Add(1, "Борис");
    } catch (const std::invalid_argument&) {
        threw = true;
    }

    //assert
    EXPECT_TRUE(threw);
    EXPECT_EQ(dictionary.Get(1), "Анна");
    EXPECT_EQ(dictionary.GetCount(), 1U);
}

TEST(TreeDictionary, AddDistinguishesSameSurnameWithDifferentYears) {
    //prepare
    struct Key {
        std::string surname;
        int year;

        bool operator<(const Key& other) const {
            if (surname != other.surname) {
                return surname < other.surname;
            }
            return year < other.year;
        }
    };
    TreeDictionary<Key, std::vector<int>> dictionary;
    dictionary.Add({"Петров", 2006}, {42});

    //act
    dictionary.Add({"Петров", 2007}, {103});

    //assert
    EXPECT_EQ(dictionary.Get({"Петров", 2006}), (std::vector<int>{42}));
    EXPECT_EQ(dictionary.Get({"Петров", 2007}), (std::vector<int>{103}));
}

TEST(TreeDictionary, GetReadsValueThroughConstInterface) {
    //prepare
    TreeDictionary<int, std::string> storage;
    storage.Add(7, "Анна");
    const IDictionary<int, std::string>& dictionary = storage;

    //act
    const auto& value = dictionary.Get(7);

    //assert
    EXPECT_EQ(value, "Анна");
}

TEST(TreeDictionary, SetReplacesValueThroughInterface) {
    //prepare
    TreeDictionary<int, std::string> storage;
    IDictionary<int, std::string>& dictionary = storage;
    dictionary.Add(7, "Анна");

    //act
    dictionary.Set(7, "Борис");

    //assert
    EXPECT_EQ(dictionary.Get(7), "Борис");
    EXPECT_EQ(dictionary.GetCount(), 1U);
}

TEST(TreeDictionary, SetReplacesListAsOneValue) {
    //prepare
    TreeDictionary<std::string, std::vector<int>> dictionary;
    dictionary.Add("Петров", {42});

    //act
    dictionary.Set("Петров", {87, 103});

    //assert
    EXPECT_EQ(dictionary.Get("Петров"), (std::vector<int>{87, 103}));
    EXPECT_EQ(dictionary.GetCount(), 1U);
}

TEST(TreeDictionary, SetThrowsForMissingKey) {
    //prepare
    TreeDictionary<int, std::string> dictionary;
    dictionary.Add(7, "Анна");
    //assert
    EXPECT_THROW(dictionary.Set(8, "Борис"), std::out_of_range);
    EXPECT_FALSE(dictionary.ContainsKey(8));
    EXPECT_EQ(dictionary.Get(7), "Анна");
}

TEST(TreeDictionary, ConstGetThrowsForMissingKey) {
    //prepare
    TreeDictionary<int, std::string> storage;
    storage.Add(7, "Анна");
    const IDictionary<int, std::string>& dictionary = storage;
    bool threw = false;

    //act
    try {
        (void)dictionary.Get(8);
    } catch (const std::out_of_range&) {
        threw = true;
    }

    //assert
    EXPECT_TRUE(threw);
}

TEST(TreeDictionary, RemoveDeletesOnlyEntry) {
    //prepare
    TreeDictionary<int, std::string> dictionary;
    dictionary.Add(7, "Анна");

    //act
    dictionary.Remove(7);

    //assert
    EXPECT_FALSE(dictionary.ContainsKey(7));
    EXPECT_EQ(dictionary.GetCount(), 0U);
}

TEST(TreeDictionary, RemovePreservesOtherEntries) {
    //prepare
    TreeDictionary<int, std::string> dictionary;
    dictionary.Add(2, "Борис");
    dictionary.Add(1, "Анна");
    dictionary.Add(3, "Вера");

    //act
    dictionary.Remove(2);

    //assert
    EXPECT_FALSE(dictionary.ContainsKey(2));
    EXPECT_EQ(dictionary.Get(1), "Анна");
    EXPECT_EQ(dictionary.Get(3), "Вера");
}

TEST(TreeDictionary, RemoveThrowsForMissingKey) {
    //prepare
    TreeDictionary<int, std::string> dictionary;
    dictionary.Add(7, "Анна");
    bool threw = false;

    //act
    try {
        dictionary.Remove(8);
    } catch (const std::out_of_range&) {
        threw = true;
    }

    //assert
    EXPECT_TRUE(threw);
    EXPECT_EQ(dictionary.Get(7), "Анна");
}

TEST(TreeDictionary, LowerBoundThrowsForEmptyDictionary) {
    //prepare
    const TreeDictionary<int, std::string> dictionary;

    bool threw = false;

    //act
    try {
        (void)dictionary.LowerBound(8);
    } catch (const std::out_of_range&) {
        threw = true;
    }

    //assert
    EXPECT_TRUE(threw);
}

TEST(TreeDictionary, LowerBoundReturnsExactValue) {
    //prepare
    TreeDictionary<int, std::string> dictionary;
    dictionary.Add(8, "Анна");
    dictionary.Add(12, "Борис");
    dictionary.Add(20, "Вера");

    //act
    const auto& value = dictionary.LowerBound(12);

    //assert
    EXPECT_EQ(value, "Борис");
    EXPECT_EQ(&value, &dictionary.Get(12));
}

TEST(TreeDictionary, LowerBoundFindsNextEntryWithOnlyLess) {
    //prepare
    struct Key {
        int number;

        bool operator<(const Key& other) const {
            return number < other.number;
        }
    };
    TreeDictionary<Key, std::string> dictionary;
    dictionary.Add({8}, "Анна");
    dictionary.Add({20}, "Борис");
    dictionary.Add({12}, "Вера");

    //act
    const auto& value = dictionary.LowerBound({9});

    //assert
    EXPECT_EQ(value, "Вера");
}

TEST(TreeDictionary, LowerBoundThrowsAboveMaximum) {
    //prepare
    TreeDictionary<int, std::string> dictionary;
    dictionary.Add(8, "Анна");
    dictionary.Add(12, "Борис");

    bool threw = false;

    //act
    try {
        (void)dictionary.LowerBound(13);
    } catch (const std::out_of_range&) {
        threw = true;
    }

    //assert
    EXPECT_TRUE(threw);
}

TEST(TreeDictionary, UpperBoundThrowsForEmptyDictionary) {
    //prepare
    const TreeDictionary<int, std::string> dictionary;

    bool threw = false;

    //act
    try {
        (void)dictionary.UpperBound(8);
    } catch (const std::out_of_range&) {
        threw = true;
    }

    //assert
    EXPECT_TRUE(threw);
}

TEST(TreeDictionary, UpperBoundSkipsExactEntry) {
    //prepare
    TreeDictionary<int, std::string> dictionary;
    dictionary.Add(8, "Анна");
    dictionary.Add(12, "Борис");
    dictionary.Add(20, "Вера");

    //act
    const auto& value = dictionary.UpperBound(12);

    //assert
    EXPECT_EQ(value, "Вера");
}

TEST(TreeDictionary, UpperBoundFindsNextEntryForMissingKey) {
    //prepare
    TreeDictionary<int, std::string> dictionary;
    dictionary.Add(20, "Анна");
    dictionary.Add(8, "Борис");
    dictionary.Add(12, "Вера");
    dictionary.Add(10, "Глеб");

    //act
    const auto& value = dictionary.UpperBound(9);

    //assert
    EXPECT_EQ(value, "Глеб");
}

TEST(TreeDictionary, UpperBoundReturnsMinimumBelowFirstKey) {
    //prepare
    TreeDictionary<int, std::string> dictionary;
    dictionary.Add(20, "Анна");
    dictionary.Add(12, "Борис");
    dictionary.Add(8, "Вера");

    //act
    const auto& value = dictionary.UpperBound(2);

    //assert
    EXPECT_EQ(value, "Вера");
}

TEST(TreeDictionary, UpperBoundThrowsAtMaximum) {
    //prepare
    TreeDictionary<int, std::string> dictionary;
    dictionary.Add(8, "Анна");
    dictionary.Add(12, "Борис");

    bool threw = false;

    //act
    try {
        (void)dictionary.UpperBound(12);
    } catch (const std::out_of_range&) {
        threw = true;
    }

    //assert
    EXPECT_TRUE(threw);
}

TEST(TreeDictionary, BoundsAndGetObserveSameUpdatedValue) {
    TreeDictionary<int, std::string> dictionary;
    dictionary.Add(2, "old");
    const auto* saved = &dictionary.Get(2);

    dictionary.Add(1, "left");
    dictionary.Add(3, "right");
    dictionary.Set(2, "new");

    ASSERT_EQ(&dictionary.Get(2), saved);
    EXPECT_EQ(&dictionary.LowerBound(2), saved);
    EXPECT_EQ(&dictionary.UpperBound(1), saved);
    EXPECT_EQ(*saved, "new");
}
