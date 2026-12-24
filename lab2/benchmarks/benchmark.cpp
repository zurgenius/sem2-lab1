#include "student_search.h"
#include "timing.h"

#include <array>
#include <iomanip>
#include <iostream>
#include <optional>
#include <random>
#include <utility>
#include <vector>

namespace {
constexpr int repeats = 100;
volatile std::size_t observed_matches = 0;

std::vector<Student> generate_students(int count) {
    const std::array names{"Петров", "Иванов", "Смирнов", "Кузнецов",
                           "Попов", "Соколов", "Орлов", "Волков"};
    std::mt19937 random(42);
    std::uniform_int_distribution<std::size_t> name(0, names.size() - 1);
    std::uniform_int_distribution<int> year(1990, 2020);
    std::vector<Student> students;
    students.reserve(count);
    for (int i = 0; i < count; ++i) {
        students.push_back({i + 1, {names[name(random)], year(random)}});
    }
    return students;
}

template <class Search> double average_search_us(Search search) {
    const double total_ms = elapsed([&search] {
        for (int i = 0; i < repeats; ++i) {
            observed_matches = search().size();
        }
    });
    return total_ms * 1000.0 / repeats;
}
}

int main() {
    const StudentKey key{"Петров", 2006};
    const int sizes[]{1000, 10000, 100000};
    std::cout << "Поиск по фамилии и году рождения: " << key.last_name << ", " << key.birth_year
              << " (среднее за " << repeats << " повторов)\n"
              << "Студентов\tПостроение, мс\tЛинейный, мкс\tПо индексу, мкс\tНайдено\n"
              << std::fixed << std::setprecision(3);

    for (int count : sizes) {
        auto students = generate_students(count);
        std::optional<StudentSearch> search;
        const double build_ms = elapsed([&search, &students] { search.emplace(std::move(students)); });
        const auto matches = search->FindLinear(key);
        if (matches != search->FindIndexed(key)) {
            std::cerr << "Результаты поиска различаются для " << count << " студентов\n";
            return 1;
        }

        const double linear_us = average_search_us([&search, &key] { return search->FindLinear(key); });
        const double indexed_us = average_search_us([&search, &key] { return search->FindIndexed(key); });
        std::cout << count << '\t' << build_ms << '\t' << linear_us << '\t'
                  << indexed_us << '\t' << matches.size() << '\n';
    }
}
