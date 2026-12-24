#include "student_search.h"
#include "timing.h"

#include <imgui.h>

#include <algorithm>
#include <memory>
#include <random>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {
constexpr int max_students = 100000;
constexpr int repeats = 100;
volatile std::size_t observed_matches = 0;

template <class Search> double average_search_us(Search search) {
    const double total_ms = elapsed([&search] {
        int run = 0;
        while (run < repeats) {
            observed_matches = search().size();
            ++run;
        }
    });
    return total_ms * 1000.0 / repeats;
}

void draw_students(const char* table, const std::vector<Student>& students, float height,
                   const std::vector<std::size_t>* positions = nullptr) {
    const auto flags = ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY;
    if (!ImGui::BeginTable(table, 3, flags, ImVec2(0, height))) {
        return;
    }
    ImGui::TableSetupColumn("ID");
    ImGui::TableSetupColumn("Фамилия");
    ImGui::TableSetupColumn("Год рождения");
    ImGui::TableSetupScrollFreeze(0, 1);
    ImGui::TableHeadersRow();

    ImGuiListClipper clipper;
    clipper.Begin(static_cast<int>(positions ? positions->size() : students.size()));
    while (clipper.Step()) {
        int row = clipper.DisplayStart;
        while (row < clipper.DisplayEnd) {
            const auto position = positions ? (*positions)[row] : static_cast<std::size_t>(row);
            const auto& student = students[position];
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::Text("%d", student.id);
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(student.key.last_name.c_str());
            ImGui::TableNextColumn();
            ImGui::Text("%d", student.key.birth_year);
            ++row;
        }
    }
    ImGui::EndTable();
}

struct StudentSearchPanel {
    std::unique_ptr<StudentSearch> search;
    int count = 10000;
    int seed = 42;
    char last_name[128] = "Петров";
    int birth_year = 2006;
    double build_ms = 0;
    double linear_us = 0;
    double indexed_us = 0;
    std::size_t linear_count = 0;
    std::vector<std::size_t> indexed_positions;
    bool compared = false;
    bool results_match = false;
    std::string error;

    void generate() {
        if (count < 0 || count > max_students) {
            throw std::invalid_argument("Количество записей должно быть от 0 до 100000");
        }
        const std::vector<std::string> names{
            "Петров", "Иванов", "Смирнов", "Кузнецов", "Попов", "Соколов", "Орлов", "Волков"
        };
        std::mt19937 random(static_cast<unsigned>(seed));
        std::uniform_int_distribution<int> name(0, static_cast<int>(names.size()) - 1);
        std::uniform_int_distribution<int> year(1990, 2020);
        std::vector<Student> students;
        students.reserve(count);
        int number = 0;
        while (number < count) {
            students.push_back({number + 1, {names[name(random)], year(random)}});
            ++number;
        }
        std::unique_ptr<StudentSearch> next_search;
        build_ms = elapsed([&next_search, &students] {
            next_search = std::make_unique<StudentSearch>(std::move(students));
        });
        search = std::move(next_search);
        compared = false;
    }

    void compare() {
        const StudentKey key{last_name, birth_year};
        const auto linear = search->FindLinear(key);
        auto indexed = search->FindIndexed(key);
        linear_us = average_search_us([this, &key] { return search->FindLinear(key); });
        indexed_us = average_search_us([this, &key] { return search->FindIndexed(key); });
        linear_count = linear.size();
        results_match = linear == indexed;
        indexed_positions = std::move(indexed);
        compared = true;
    }

    void draw() {
        ImGui::InputInt("Число студентов", &count);
        ImGui::InputInt("Зерно генератора", &seed);
        const bool generate_clicked = ImGui::Button("Сгенерировать и построить индекс");
        ImGui::Separator();
        const bool name_changed = ImGui::InputText("Фамилия", last_name, sizeof(last_name));
        const bool year_changed = ImGui::InputInt("Год рождения", &birth_year);
        if (name_changed || year_changed) {
            compared = false;
        }
        ImGui::BeginDisabled(!search);
        const bool compare_clicked = ImGui::Button("Сравнить поиск");
        ImGui::EndDisabled();

        try {
            if (generate_clicked) {
                generate();
                error = "";
            }
            if (compare_clicked) {
                compare();
                error = "";
            }
        } catch (const std::exception& exception) {
            error = exception.what();
        }
        if (!error.empty()) {
            ImGui::TextWrapped("%s", error.c_str());
        }
        if (!search) {
            return;
        }

        const auto& students = search->GetStudents();
        ImGui::Text("Записей: %zu. Построение индекса: %.3f мс", students.size(), build_ms);
        if (compared) {
            ImGui::Text("Среднее за %d повторов одного запроса", repeats);
            ImGui::Text("Линейный поиск: %.3f мкс, найдено %zu", linear_us, linear_count);
            ImGui::Text("Поиск по индексу: %.3f мкс, найдено %zu", indexed_us, indexed_positions.size());
            ImGui::TextUnformatted(results_match ? "Результаты совпадают" : "Результаты различаются");
        }
        const float available_height = ImGui::GetContentRegionAvail().y;
        const float table_height = std::max(100.0f, available_height * (compared ? 0.43f : 0.9f));
        ImGui::TextUnformatted("Исходный массив");
        draw_students("students", students, table_height);
        if (compared) {
            ImGui::TextUnformatted("Результаты по индексу");
            draw_students("matches", students, table_height, &indexed_positions);
        }
    }
};
}

void draw_lab2() {
    static StudentSearchPanel panel;
    panel.draw();
}
