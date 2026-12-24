#include "avl_tree.h"
#include "tree_dictionary.h"

#include <imgui.h>
#include <misc/cpp/imgui_stdlib.h>

#include <algorithm>
#include <cstdint>
#include <limits>
#include <memory>
#include <random>
#include <stdexcept>
#include <string>
#include <unordered_set>
#include <vector>

namespace {
struct VisualNode {
    int key;
    int parent;
    int depth;
    int column;
};

void draw_tree(const AVLTree<int>& tree, int selected_key) {
    const auto count = tree.get_size();
    if (count == 0) {
        ImGui::TextUnformatted("Дерево пусто");
        return;
    }
    if (count > 1000) {
        ImGui::TextUnformatted("Слишком много узлов для отрисовки (предел 1000)");
        return;
    }

    std::vector<VisualNode> nodes;
    nodes.reserve(count);
    tree.visit_preorder([&nodes](int key, int depth) {
        int parent = static_cast<int>(nodes.size()) - 1;
        while (parent >= 0 && nodes[parent].depth >= depth) {
            parent = nodes[parent].parent;
        }
        nodes.push_back({key, parent, depth, 0});
    });
    // Сортировка по ключу даёт горизонтальные позиции в порядке ЛКП.
    std::vector<int> indices(nodes.size());
    for (std::size_t i = 0; i < nodes.size(); ++i) indices[i] = static_cast<int>(i);
    std::sort(indices.begin(), indices.end(), [&nodes](int a, int b) { return nodes[a].key < nodes[b].key; });
    for (std::size_t i = 0; i < indices.size(); ++i) nodes[indices[i]].column = static_cast<int>(i);
    int max_depth = 0;
    for (const auto& node : nodes) {
        max_depth = std::max(max_depth, node.depth);
    }
    const float step_x = 68.0f;
    const float step_y = 70.0f;
    const float radius = 20.0f;
    const float margin_x = step_x / 2;
    ImGui::BeginChild("canvas", ImVec2(0, 0), true, ImGuiWindowFlags_HorizontalScrollbar);
    const ImVec2 origin = ImGui::GetCursorScreenPos();
    ImDrawList* draw = ImGui::GetWindowDrawList();
    auto center = [&origin, &margin_x, &step_x, &step_y](const VisualNode& node) {
        return ImVec2(origin.x + margin_x + node.column * step_x,
                      origin.y + 32 + node.depth * step_y);
    };

    for (const auto& node : nodes) {
        if (node.parent >= 0) {
            draw->AddLine(center(nodes[node.parent]), center(node), IM_COL32(120, 145, 165, 255), 2.0f);
        }
    }
    for (const auto& node : nodes) {
        const ImVec2 point = center(node);
        const ImU32 color = node.key == selected_key ? IM_COL32(25, 133, 144, 255)
                                                    : IM_COL32(40, 53, 69, 255);
        draw->AddCircleFilled(point, radius, color);
        draw->AddCircle(point, radius, IM_COL32(150, 215, 220, 255), 0, 1.5f);
        const auto label = std::to_string(node.key);
        const auto size = ImGui::CalcTextSize(label.c_str());
        draw->AddText(ImVec2(point.x - size.x / 2, point.y - size.y / 2),
                      IM_COL32_WHITE, label.c_str());
    }

    ImGui::Dummy(ImVec2(nodes.size() * step_x, 76 + max_depth * step_y));
    ImGui::EndChild();
}

struct DictionaryPanel {
    using Dictionary = IDictionary<int, std::string>;
    std::unique_ptr<Dictionary> dictionary = std::make_unique<TreeDictionary<int, std::string>>();
    int key = 8;
    std::string value;
    int count = 12;
    int minimum = 0;
    int maximum = 99;
    int seed = 42;
    std::string status;

    template <class Action> void run(Action action) {
        try {
            action();
        } catch (const std::invalid_argument&) {
            status = "Ключ уже существует";
        } catch (const std::out_of_range&) {
            status = "Ключ не найден";
        } catch (const std::overflow_error&) {
            status = "Словарь заполнен";
        } catch (const std::exception&) {
            status = "Не удалось выполнить операцию";
        }
    }

    void draw_operations() {
        Dictionary& entries = *dictionary;
        ImGui::InputInt("Ключ", &key);
        ImGui::InputText("Значение", &value);
        if (ImGui::Button("Добавить")) run([this, &entries] {
            entries.Add(key, value);
            status = "Запись добавлена";
        });
        ImGui::SameLine();
        if (ImGui::Button("Найти")) run([this, &entries] {
            value = entries.Get(key);
            status = "Запись найдена";
        });
        if (ImGui::Button("Изменить")) run([this, &entries] {
            entries.Set(key, value);
            status = "Значение изменено";
        });
        ImGui::SameLine();
        if (ImGui::Button("Удалить")) run([this, &entries] {
            entries.Remove(key);
            status = "Запись удалена";
        });
    }

    void generate() {
        const std::int64_t range = static_cast<std::int64_t>(maximum) - minimum + 1;
        if (count < 0 || count > 100000) {
            status = "Количество записей должно быть от 0 до 100000";
            return;
        }
        if (range <= 0 || count > range) {
            status = "В диапазоне должно быть достаточно разных ключей";
            return;
        }

        std::unique_ptr<Dictionary> next = std::make_unique<TreeDictionary<int, std::string>>();
        std::mt19937 random(static_cast<unsigned>(seed));
        std::vector<int> keys;
        keys.reserve(count);
        std::unordered_set<int> used;
        used.reserve(count);
        // При совпадении берём только что добавленную в диапазон верхнюю границу.
        for (std::int64_t upper = static_cast<std::int64_t>(maximum) - count + 1;
             upper <= maximum; ++upper) {
            std::uniform_int_distribution<int> distribution(minimum, static_cast<int>(upper));
            int generated = distribution(random);
            if (!used.insert(generated).second) {
                generated = static_cast<int>(upper);
                used.insert(generated);
            }
            keys.push_back(generated);
        }
        std::shuffle(keys.begin(), keys.end(), random);
        for (int generated : keys) {
            next->Add(generated, "Значение " + std::to_string(generated));
        }

        dictionary = std::move(next);
        status = "Словарь заполнен";
    }

    void draw() {
        ImGui::BeginChild("controls", ImVec2(340, 0), true);
        draw_operations();
        ImGui::Separator();
        ImGui::InputInt("Количество", &count);
        ImGui::InputInt("Минимальный ключ", &minimum);
        ImGui::InputInt("Максимальный ключ", &maximum);
        ImGui::InputInt("Зерно генератора", &seed);
        if (ImGui::Button("Заполнить случайно")) {
            run([this] { generate(); });
        }
        ImGui::Separator();
        ImGui::TextWrapped("%s", status.c_str());
        ImGui::EndChild();

        ImGui::SameLine();
        ImGui::BeginChild("view", ImVec2(0, 0), true);
        const Dictionary& entries = *dictionary;
        ImGui::Text("Записей: %zu", entries.GetCount());
        ImGui::Separator();
        ImGui::Text("Запись по ключу %d", key);
        if (entries.ContainsKey(key)) {
            const auto& stored = entries.Get(key);
            ImGui::TextWrapped("Значение: %s", stored.empty() ? "(пустая строка)" : stored.c_str());
        } else {
            ImGui::TextUnformatted("Записи нет");
        }
        ImGui::EndChild();
    }
};

struct TreePanel {
    std::unique_ptr<AVLTree<int>> tree = std::make_unique<AVLTree<int>>();
    std::unique_ptr<AVLTree<int>> result;
    int key = 8;
    int count = 12;
    int minimum = 0;
    int maximum = 99;
    int seed = 42;
    int map_mode = 0;
    int where_mode = 0;
    std::string status;
    bool show_result = false;

    template <class Action> void run(Action action) {
        try {
            action();
        } catch (const std::exception& error) {
            status = error.what();
        }
    }

    void draw() {
        ImGui::BeginChild("controls", ImVec2(340, 0), true);
        ImGui::TextUnformatted("AVL-дерево");
        ImGui::InputInt("Ключ", &key);
        if (ImGui::Button("Добавить")) status = tree->insert(key) ? "Добавлено" : "Ключ уже существует";
        ImGui::SameLine();
        if (ImGui::Button("Найти")) status = tree->contains(key) ? "Найдено" : "Не найдено";
        ImGui::SameLine();
        if (ImGui::Button("Удалить")) status = tree->delete_node(key) ? "Удалено" : "Не найдено";
        if (ImGui::Button("Очистить")) { tree = std::make_unique<AVLTree<int>>(); status = "Дерево очищено"; }
        ImGui::Separator();
        ImGui::InputInt("Количество", &count);
        ImGui::InputInt("Минимум", &minimum);
        ImGui::InputInt("Максимум", &maximum);
        ImGui::InputInt("Зерно генератора", &seed);
        if (ImGui::Button("Заполнить случайно")) run([this] {
            if (count < 0 || count > 100000 || minimum > maximum) throw std::invalid_argument("Некорректное количество или диапазон");
            auto next = std::make_unique<AVLTree<int>>();
            std::mt19937 random(static_cast<unsigned>(seed));
            std::uniform_int_distribution<int> distribution(minimum, maximum);
            for (int i = 0; i < count; ++i) next->insert(distribution(random));
            tree = std::move(next); status = "Дерево заполнено";
        });
        ImGui::Separator();
        const char* maps[] = {"Сменить знак", "Модуль числа"};
        ImGui::Combo("Преобразование (map)", &map_mode, maps, 2);
        if (ImGui::Button("Применить map")) run([this] {
            auto transformed = tree->map([this](int value) {
                if (value == std::numeric_limits<int>::min()) throw std::overflow_error("Нельзя изменить знак минимального int");
                return map_mode == 0 ? -value : (value < 0 ? -value : value);
            });
            result = std::make_unique<AVLTree<int>>(std::move(transformed)); show_result = true; status = "Преобразование выполнено";
        });
        const char* filters[] = {"Чётные", "Нечётные", "Положительные"};
        ImGui::Combo("Фильтр (where)", &where_mode, filters, 3);
        if (ImGui::Button("Применить where")) run([this] {
            auto filtered = tree->where([this](int value) { return where_mode == 0 ? value % 2 == 0 : where_mode == 1 ? value % 2 != 0 : value > 0; });
            result = std::make_unique<AVLTree<int>>(std::move(filtered)); show_result = true; status = "Фильтрация выполнена";
        });
        if (ImGui::Button("Вычислить сумму")) run([this] {
            auto sum = tree->reduce<long long>([](int value, long long total) { return total + value; }, 0LL);
            status = "Сумма: " + std::to_string(sum);
        });
        ImGui::Separator();
        ImGui::TextWrapped("%s", status.c_str());
        ImGui::EndChild();
        ImGui::SameLine();
        ImGui::BeginChild("view", ImVec2(0, 0));
        if (ImGui::RadioButton("Основное дерево", !show_result)) show_result = false;
        ImGui::SameLine();
        if (ImGui::RadioButton("Результат", show_result)) show_result = true;
        if (show_result && result) {
            ImGui::SameLine();
            if (ImGui::Button("Сделать основным")) { tree = std::move(result); show_result = false; }
        }
        const AVLTree<int>& shown = show_result && result ? *result : *tree;
        ImGui::Text("Узлов: %zu, высота: %d", shown.get_size(), shown.get_height());
        draw_tree(shown, key);
        ImGui::EndChild();
    }
};
}

void draw_lab1() {
    static DictionaryPanel dictionary;
    static TreePanel tree;
    if (ImGui::BeginTabBar("lab1")) {
        if (ImGui::BeginTabItem("Словарь")) {
            dictionary.draw();
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("AVL-дерево")) {
            tree.draw();
            ImGui::EndTabItem();
        }
        ImGui::EndTabBar();
    }
}
