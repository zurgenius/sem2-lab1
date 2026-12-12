#include "student_search.h"

#include <gtest/gtest.h>

#include <cstddef>
#include <vector>

TEST(StudentSearch, ConstructorPreservesInputOrder) {
    //prepare
    const std::vector<Student> students{{42, {"Петров", 2006}}, {7, {"Иванов", 2005}}};

    //act
    const StudentSearch search(students);

    //assert
    EXPECT_EQ(search.GetStudents().size(), 2U);
    EXPECT_EQ(search.GetStudents()[0].id, 42);
    EXPECT_EQ(search.GetStudents()[1].id, 7);
}

TEST(StudentSearch, FindLinearReturnsEmptyForEmptyArray) {
    //prepare
    const StudentSearch search(std::vector<Student>{});

    //act
    const auto positions = search.FindLinear({"Петров", 2006});

    //assert
    EXPECT_TRUE(positions.empty());
}

TEST(StudentSearch, FindLinearMatchesBothFields) {
    //prepare
    const StudentSearch search({
        {42, {"Петров", 2007}}, {7, {"Иванов", 2006}}, {87, {"Петров", 2006}}
    });

    //act
    const auto positions = search.FindLinear({"Петров", 2006});

    //assert
    EXPECT_EQ(positions, (std::vector<std::size_t>{2}));
}

TEST(StudentSearch, FindLinearReturnsAllMatchingPositions) {
    //prepare
    const StudentSearch search({
        {87, {"Петров", 2006}}, {7, {"Иванов", 2006}}, {42, {"Петров", 2006}}
    });

    //act
    const auto positions = search.FindLinear({"Петров", 2006});

    //assert
    EXPECT_EQ(positions, (std::vector<std::size_t>{0, 2}));
}

TEST(StudentSearch, FindLinearReturnsEmptyForMissingYear) {
    //prepare
    const StudentSearch search({{42, {"Петров", 2006}}});

    //act
    const auto positions = search.FindLinear({"Петров", 2007});

    //assert
    EXPECT_TRUE(positions.empty());
}

TEST(StudentSearch, FindIndexedReturnsEmptyForEmptyArray) {
    //prepare
    const StudentSearch search(std::vector<Student>{});

    //act
    const auto positions = search.FindIndexed({"Петров", 2006});

    //assert
    EXPECT_TRUE(positions.empty());
}

TEST(StudentSearch, FindIndexedMatchesBothFields) {
    //prepare
    const StudentSearch search({
        {42, {"Петров", 2007}}, {7, {"Иванов", 2006}}, {87, {"Петров", 2006}}
    });

    //act
    const auto positions = search.FindIndexed({"Петров", 2006});

    //assert
    EXPECT_EQ(positions, (std::vector<std::size_t>{2}));
}

TEST(StudentSearch, FindIndexedReturnsAllMatchingPositions) {
    //prepare
    const StudentSearch search({
        {87, {"Петров", 2006}}, {7, {"Иванов", 2006}}, {42, {"Петров", 2006}}
    });

    //act
    const auto positions = search.FindIndexed({"Петров", 2006});

    //assert
    EXPECT_EQ(positions, (std::vector<std::size_t>{0, 2}));
}

TEST(StudentSearch, FindIndexedReturnsEmptyForMissingYear) {
    //prepare
    const StudentSearch search({{42, {"Петров", 2006}}});

    //act
    const auto positions = search.FindIndexed({"Петров", 2007});

    //assert
    EXPECT_TRUE(positions.empty());
}
