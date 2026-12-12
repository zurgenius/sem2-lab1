#pragma once

#include "index.h"

#include <cstddef>
#include <string>
#include <utility>
#include <vector>

struct StudentKey {
    std::string last_name;
    int birth_year;

    bool operator<(const StudentKey& other) const {
        if (last_name != other.last_name) {
            return last_name < other.last_name;
        }
        return birth_year < other.birth_year;
    }
};

struct Student {
    int id;
    StudentKey key;
};

class StudentSearch {
  private:
    std::vector<Student> students_;
    Index<StudentKey, std::size_t> index_;

  public:
    explicit StudentSearch(std::vector<Student> students) : students_(std::move(students)) {
        std::size_t position = 0;
        while (position < students_.size()) {
            index_.Add(students_[position].key, position);
            ++position;
        }
    }

    const std::vector<Student>& GetStudents() const {
        return students_;
    }

    std::vector<std::size_t> FindLinear(const StudentKey& key) const {
        std::vector<std::size_t> positions;
        std::size_t position = 0;
        while (position < students_.size()) {
            const auto& current = students_[position].key;
            if (current.last_name == key.last_name && current.birth_year == key.birth_year) {
                positions.push_back(position);
            }
            ++position;
        }
        return positions;
    }

    std::vector<std::size_t> FindIndexed(const StudentKey& key) const {
        return index_.FindExact(key);
    }
};
