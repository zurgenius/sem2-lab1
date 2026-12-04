#include "binary_search_tree.h"
#include "utils.h"

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#define GL_SILENCE_DEPRECATION
#include <GLFW/glfw3.h>

#include <algorithm>
#include <charconv>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <limits>
#include <memory>
#include <random>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace {
struct VisualNode { int value; int parent; int depth; int column; };
struct Slot { int parent; int depth; bool left; };

std::string encode(int value) { return std::to_string(value); }

std::vector<VisualNode> visual_nodes(std::string_view input) {
    std::vector<VisualNode> nodes;
    std::vector<Slot> pending{{-1, 0, false}};
    while (!pending.empty()) {
        Slot slot = pending.back();
        pending.pop_back();
        if (input.front() == '#') { input.remove_prefix(1); continue; }
        auto colon = input.find(':');
        int length = parse_integer<int>(input.substr(0, colon));
        input.remove_prefix(colon + 1);
        int value = parse_integer<int>(input.substr(0, length));
        input.remove_prefix(length);
        int index = static_cast<int>(nodes.size());
        nodes.push_back({value, slot.parent, slot.depth, 0});
        pending.push_back({index, slot.depth + 1, false});
        pending.push_back({index, slot.depth + 1, true});
    }
    // KLP записывает левого ребёнка перед правым; сортировка по ключу даёт позиции ЛКП.
    std::vector<int> indices(nodes.size());
    for (std::size_t i = 0; i < nodes.size(); ++i) indices[i] = static_cast<int>(i);
    std::sort(indices.begin(), indices.end(), [&](int a, int b) { return nodes[a].value < nodes[b].value; });
    for (std::size_t i = 0; i < indices.size(); ++i) nodes[indices[i]].column = static_cast<int>(i);
    return nodes;
}

struct App {
    std::unique_ptr<BinarySearchTree<int>> tree = std::make_unique<BinarySearchTree<int>>();
    std::unique_ptr<BinarySearchTree<int>> result;
    int key = 8;
    int count = 12;
    int minimum = 0;
    int maximum = 99;
    int seed = 42;
    int map_mode = 0;
    int where_mode = 0;
    char text[65536] = "";
    std::string status;
    bool show_result = false;

    template <class Action> void run(Action action) {
        try {
            action();
        } catch (const std::exception& error) {
            const std::string_view message = error.what();
            if (message == "Invalid number") status = "Некорректное число";
            else if (message == "Incomplete tree") status = "Строка дерева обрезана";
            else if (message == "Invalid value length") status = "Некорректная длина значения";
            else if (message == "Unexpected data after the tree") status = "Лишние данные после дерева";
            else if (message == "Tree keys are not strictly ordered") status = "Ключи дерева нарушают порядок или повторяются";
            else status = error.what();
        }
    }

    void draw_tree(const BinarySearchTree<int>& shown) {
        auto n = shown.get_size();
        if (n == 0) { ImGui::TextUnformatted("Дерево пусто"); return; }
        if (n > 1000) { ImGui::TextUnformatted("Слишком много узлов для отрисовки (предел 1000)"); return; }
        auto nodes = visual_nodes(shown.to_string(encode));
        int max_depth = 0;
        for (const auto& node : nodes) max_depth = std::max(max_depth, node.depth);
        const float step_x = 68.0f, step_y = 70.0f, radius = 20.0f;
        ImGui::BeginChild("canvas", ImVec2(0, 0), true, ImGuiWindowFlags_HorizontalScrollbar);
        ImVec2 origin = ImGui::GetCursorScreenPos();
        ImDrawList* draw = ImGui::GetWindowDrawList();
        auto center = [&](const VisualNode& node) { return ImVec2(origin.x + 35 + node.column * step_x, origin.y + 32 + node.depth * step_y); };
        for (const auto& node : nodes) {
            if (node.parent >= 0) draw->AddLine(center(nodes[node.parent]), center(node), IM_COL32(120, 145, 165, 255), 2.0f);
        }
        for (const auto& node : nodes) {
            auto point = center(node);
            draw->AddCircleFilled(point, radius, node.value == key ? IM_COL32(25, 133, 144, 255) : IM_COL32(40, 53, 69, 255));
            draw->AddCircle(point, radius, IM_COL32(150, 215, 220, 255), 0, 1.5f);
            auto label = std::to_string(node.value);
            auto size = ImGui::CalcTextSize(label.c_str());
            draw->AddText(ImVec2(point.x - size.x / 2, point.y - size.y / 2), IM_COL32_WHITE, label.c_str());
        }
        ImGui::Dummy(ImVec2(70 + nodes.size() * step_x, 70 + max_depth * step_y));
        ImGui::EndChild();
    }

    void draw() {
        ImGui::SetNextWindowPos(ImVec2(0, 0));
        ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize);
        ImGui::Begin("Бинарное дерево поиска", nullptr, ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse);
        ImGui::BeginChild("controls", ImVec2(340, 0), true);
        ImGui::TextUnformatted("Бинарное дерево поиска");
        ImGui::InputInt("Ключ", &key);
        if (ImGui::Button("Добавить")) status = tree->insert(key) ? "Добавлено" : "Ключ уже существует";
        ImGui::SameLine();
        if (ImGui::Button("Найти")) status = tree->contains(key) ? "Найдено" : "Не найдено";
        ImGui::SameLine();
        if (ImGui::Button("Удалить")) status = tree->erase(key) ? "Удалено" : "Не найдено";
        if (ImGui::Button("Очистить")) { tree = std::make_unique<BinarySearchTree<int>>(); status = "Дерево очищено"; }
        ImGui::Separator();
        ImGui::InputInt("Количество", &count);
        ImGui::InputInt("Минимум", &minimum);
        ImGui::InputInt("Максимум", &maximum);
        ImGui::InputInt("Зерно генератора", &seed);
        if (ImGui::Button("Заполнить случайно")) run([&] {
            if (count < 0 || count > 100000 || minimum > maximum) throw std::invalid_argument("Некорректное количество или диапазон");
            auto next = std::make_unique<BinarySearchTree<int>>();
            std::mt19937 random(static_cast<unsigned>(seed));
            std::uniform_int_distribution<int> distribution(minimum, maximum);
            for (int i = 0; i < count; ++i) next->insert(distribution(random));
            tree = std::move(next); status = "Дерево заполнено";
        });
        ImGui::Separator();
        const char* maps[] = {"Сменить знак", "Модуль числа"};
        ImGui::Combo("Преобразование (map)", &map_mode, maps, 2);
        if (ImGui::Button("Применить map")) run([&] {
            auto transformed = tree->map([&](int value) {
                if (value == std::numeric_limits<int>::min()) throw std::overflow_error("Нельзя изменить знак минимального int");
                return map_mode == 0 ? -value : (value < 0 ? -value : value);
            });
            result = std::make_unique<BinarySearchTree<int>>(std::move(transformed)); show_result = true; status = "Преобразование выполнено";
        });
        const char* filters[] = {"Чётные", "Нечётные", "Положительные"};
        ImGui::Combo("Фильтр (where)", &where_mode, filters, 3);
        if (ImGui::Button("Применить where")) run([&] {
            auto filtered = tree->where([&](int value) { return where_mode == 0 ? value % 2 == 0 : where_mode == 1 ? value % 2 != 0 : value > 0; });
            result = std::make_unique<BinarySearchTree<int>>(std::move(filtered)); show_result = true; status = "Фильтрация выполнена";
        });
        if (ImGui::Button("Вычислить сумму")) run([&] {
            auto sum = tree->reduce([](int value, long long total) { return total + value; }, 0LL);
            status = "Сумма: " + std::to_string(sum);
        });
        ImGui::Separator();
        if (ImGui::Button("Сохранить в строку")) run([&] {
            auto serialized = tree->to_string(encode);
            if (serialized.size() >= sizeof(text)) throw std::length_error("Строка дерева превышает размер буфера");
            std::memcpy(text, serialized.c_str(), serialized.size() + 1); status = "Сохранено в строку";
        });
        if (ImGui::Button("Загрузить из строки")) run([&] {
            auto loaded = BinarySearchTree<int>::from_string(text, parse_integer<int>);
            tree = std::make_unique<BinarySearchTree<int>>(std::move(loaded)); status = "Дерево загружено";
        });
        ImGui::InputTextMultiline("##serialized", text, sizeof(text), ImVec2(-1, 85));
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
        const BinarySearchTree<int>& shown = show_result && result ? *result : *tree;
        ImGui::Text("Узлов: %zu", shown.get_size());
        draw_tree(shown);
        ImGui::EndChild();
        ImGui::End();
    }
};
}

int run_gui() {
    if (!glfwInit()) return 1;
#ifdef __APPLE__
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 2);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
#endif
    GLFWwindow* window = glfwCreateWindow(1280, 800, "Бинарное дерево поиска", nullptr, nullptr);
    if (!window) { glfwTerminate(); return 1; }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::GetIO().IniFilename = nullptr;
    const char* font_paths[] = {
        "/System/Library/Fonts/Supplemental/Arial.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/usr/share/fonts/truetype/liberation2/LiberationSans-Regular.ttf",
        "C:/Windows/Fonts/arial.ttf",
    };
    for (const char* path : font_paths) {
        if (std::ifstream(path).good()) {
            ImGui::GetIO().Fonts->AddFontFromFileTTF(
                path, 18.0f, nullptr, ImGui::GetIO().Fonts->GetGlyphRangesCyrillic());
            break;
        }
    }
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
#ifdef __APPLE__
    ImGui_ImplOpenGL3_Init("#version 150");
#else
    ImGui_ImplOpenGL3_Init("#version 130");
#endif
    App app;
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
        app.draw();
        ImGui::Render();
        int width, height;
        glfwGetFramebufferSize(window, &width, &height);
        glViewport(0, 0, width, height);
        glClearColor(0.08f, 0.10f, 0.13f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(window);
    }
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
