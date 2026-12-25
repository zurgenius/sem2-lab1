#include "components.h"

#include <cstdint>
#include <imgui.h>
#include <limits>
#include <memory>
#include <random>
#include <stdexcept>
#include <string>
#include <utility>

namespace {
struct TreePanel {
    std::unique_ptr<AVLTree<int>> tree = std::make_unique<AVLTree<int>>();
    std::unique_ptr<AVLTree<int>> result;
    int key = 8;
    GenerationForm form;
    int map_mode = 0;
    int where_mode = 0;
    std::string status;
    bool show_result = false;

    template <class Action> void run(Action action) {
        try {
            action();
        } catch (const std::exception &error) {
            status = error.what();
        }
    }

    void draw_operations() {
        ImGui::TextUnformatted("AVL-дерево");
        ImGui::InputInt("Ключ", &key);
        if (ImGui::Button("Добавить"))
            status = tree->insert(key) ? "Добавлено" : "Ключ уже существует";
        ImGui::SameLine();
        if (ImGui::Button("Найти"))
            status = tree->contains(key) ? "Найдено" : "Не найдено";
        ImGui::SameLine();
        if (ImGui::Button("Удалить"))
            status = tree->delete_node(key) ? "Удалено" : "Не найдено";
        if (ImGui::Button("Очистить")) {
            tree = std::make_unique<AVLTree<int>>();
            status = "Дерево очищено";
        }
    }

    void generate() {
        if (form.count < 0 || form.count > 100000 || form.minimum > form.maximum) {
            throw std::invalid_argument("Некорректное количество или диапазон");
        }
        auto next = std::make_unique<AVLTree<int>>();
        std::mt19937 random(form.seed);
        std::uniform_int_distribution<int> pick(form.minimum, form.maximum);
        for (int index = 0; index < form.count; ++index) {
            next->insert(pick(random));
        }
        tree = std::move(next);
        status = "Дерево заполнено";
    }

    void apply_map() {
        auto transformed = tree->map([this](int value) {
            if (value == std::numeric_limits<int>::min()) {
                throw std::overflow_error("Нельзя изменить знак минимального int");
            }
            return map_mode == 0 ? -value : (value < 0 ? -value : value);
        });
        result = std::make_unique<AVLTree<int>>(std::move(transformed));
        show_result = true;
        status = "Преобразование выполнено";
    }

    void apply_where() {
        auto filtered = tree->where([this](int value) {
            if (where_mode == 0)
                return value % 2 == 0;
            if (where_mode == 1)
                return value % 2 != 0;
            return value > 0;
        });
        result = std::make_unique<AVLTree<int>>(std::move(filtered));
        show_result = true;
        status = "Фильтрация выполнена";
    }

    void calculate_sum() {
        const auto sum = tree->reduce<std::int64_t>(
            [](int value, std::int64_t total) { return total + value; }, 0);
        status = "Сумма: " + std::to_string(sum);
    }

    void draw_transformations() {
        ImGui::Combo("Преобразование (map)", &map_mode, "Сменить знак\0Модуль числа\0");
        if (ImGui::Button("Применить map")) {
            run([this] { apply_map(); });
        }
        ImGui::Combo("Фильтр (where)", &where_mode, "Чётные\0Нечётные\0Положительные\0");
        if (ImGui::Button("Применить where")) {
            run([this] { apply_where(); });
        }
        if (ImGui::Button("Вычислить сумму")) {
            run([this] { calculate_sum(); });
        }
    }

    void draw_view() {
        ImGui::BeginChild("view", ImVec2(0, 0));
        if (ImGui::RadioButton("Основное дерево", !show_result))
            show_result = false;
        ImGui::SameLine();
        if (ImGui::RadioButton("Результат", show_result))
            show_result = true;
        if (show_result && result) {
            ImGui::SameLine();
            if (ImGui::Button("Сделать основным")) {
                tree = std::move(result);
                show_result = false;
            }
        }
        const AVLTree<int> &shown = show_result && result ? *result : *tree;
        ImGui::Text("Узлов: %zu, высота: %d", shown.get_size(), shown.get_height());
        draw_tree(shown, key);
        ImGui::EndChild();
    }

    void draw() {
        ImGui::BeginChild("controls", ImVec2(340, 0), true);
        draw_operations();
        ImGui::Separator();
        if (form.draw()) {
            run([this] { generate(); });
        }
        ImGui::Separator();
        draw_transformations();
        ImGui::Separator();
        ImGui::TextWrapped("%s", status.c_str());
        ImGui::EndChild();

        ImGui::SameLine();
        draw_view();
    }
};
} // namespace

void draw_tree_panel() {
    static TreePanel panel;
    panel.draw();
}
