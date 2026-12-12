#include "index.h"

#include <gtest/gtest.h>

#include <string>
#include <vector>

TEST(Index, AddCreatesListForFirstKey) {
    //prepare
    Index<std::string, int> index;

    //act
    index.Add("Петров", 42);

    //assert
    EXPECT_EQ(index.FindExact("Петров"), (std::vector<int>{42}));
}

TEST(Index, AddAppendsIdToExistingList) {
    //prepare
    Index<std::string, int> index;
    index.Add("Петров", 42);

    //act
    index.Add("Петров", 87);

    //assert
    EXPECT_EQ(index.FindExact("Петров"), (std::vector<int>{42, 87}));
}

TEST(Index, AddSeparatesSameSurnameWithDifferentYears) {
    //prepare
    struct Key {
        std::string last_name;
        int birth_year;

        bool operator<(const Key& other) const {
            if (last_name != other.last_name) {
                return last_name < other.last_name;
            }
            return birth_year < other.birth_year;
        }
    };
    Index<Key, int> index;
    index.Add({"Петров", 2006}, 42);

    //act
    index.Add({"Петров", 2007}, 103);

    //assert
    EXPECT_EQ(index.FindExact({"Петров", 2006}), (std::vector<int>{42}));
    EXPECT_EQ(index.FindExact({"Петров", 2007}), (std::vector<int>{103}));
}

TEST(Index, AddSeparatesDifferentSurnamesWithSameYear) {
    //prepare
    struct Key {
        std::string last_name;
        int birth_year;

        bool operator<(const Key& other) const {
            if (last_name != other.last_name) {
                return last_name < other.last_name;
            }
            return birth_year < other.birth_year;
        }
    };
    Index<Key, int> index;
    index.Add({"Петров", 2006}, 42);

    //act
    index.Add({"Иванов", 2006}, 103);

    //assert
    EXPECT_EQ(index.FindExact({"Петров", 2006}), (std::vector<int>{42}));
    EXPECT_EQ(index.FindExact({"Иванов", 2006}), (std::vector<int>{103}));
}

TEST(Index, AddStoresIdLargerThanInt) {
    //prepare
    Index<std::string, long long> index;
    const long long id = 3'000'000'000LL;

    //act
    index.Add("Петров", id);

    //assert
    EXPECT_EQ(index.FindExact("Петров"), (std::vector<long long>{id}));
}

TEST(Index, FindExactReturnsEmptyListForEmptyIndex) {
    //prepare
    const Index<std::string, int> index;

    //act
    const auto ids = index.FindExact("Петров");

    //assert
    EXPECT_TRUE(ids.empty());
}

TEST(Index, FindExactReturnsOnlyIdsForRequestedKey) {
    //prepare
    Index<std::string, int> index;
    index.Add("Петров", 42);
    index.Add("Иванов", 103);

    //act
    const auto ids = index.FindExact("Иванов");

    //assert
    EXPECT_EQ(ids, (std::vector<int>{103}));
}

TEST(Index, FindExactReturnsEmptyListForMissingKey) {
    //prepare
    Index<int, int> index;
    index.Add(10, 42);
    index.Add(30, 103);

    //act
    const auto ids = index.FindExact(20);

    //assert
    EXPECT_TRUE(ids.empty());
}

TEST(Index, FindExactReturnsIdsInInsertionOrder) {
    //prepare
    Index<std::string, int> index;
    index.Add("Петров", 87);
    index.Add("Иванов", 103);
    index.Add("Петров", 42);
    index.Add("Петров", 54);

    //act
    const auto ids = index.FindExact("Петров");

    //assert
    EXPECT_EQ(ids, (std::vector<int>{87, 42, 54}));
}

TEST(Index, FindExactSupportsStringIds) {
    //prepare
    Index<int, std::string> index;
    index.Add(7, "order-42");

    //act
    const auto ids = index.FindExact(7);

    //assert
    EXPECT_EQ(ids, (std::vector<std::string>{"order-42"}));
}
