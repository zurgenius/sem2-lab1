#include "components.h"

#include <imgui.h>

#include <algorithm>
#include <iterator>
#include <string>

namespace {
struct VisualNode {
    int key;
    int parent;
    int depth;
    int column;
};
} // namespace

void draw_tree(const AVLTree<int> &tree, int selected_key) {
    const auto count = tree.get_size();
    if (count == 0) {
        ImGui::TextUnformatted("Дерево пусто");
        return;
    }
    const int max_nodes = 1000;
    if (count > max_nodes) {
        ImGui::TextUnformatted("Слишком много узлов для отрисовки (предел 1000)");
        return;
    }

    VisualNode nodes[max_nodes];
    int indices[max_nodes];
    int used = 0;
    int max_depth = 0;
    tree.visit_preorder([&nodes, &used, &max_depth](int key, int depth) {
        int parent = used - 1;
        while (parent >= 0 && nodes[parent].depth >= depth) {
            parent = nodes[parent].parent;
        }
        nodes[used] = {key, parent, depth, 0};
        ++used;
        max_depth = std::max(max_depth, depth);
    });

    // Сортировка по ключу даёт горизонтальные позиции в порядке ЛКП.
    for (int index = 0; index < used; ++index) {
        indices[index] = index;
    }
    std::sort(std::begin(indices), std::begin(indices) + used,
              [&nodes](int a, int b) { return nodes[a].key < nodes[b].key; });
    for (int column = 0; column < used; ++column) {
        nodes[indices[column]].column = column;
    }
    const float step_x = 68.0f;
    const float step_y = 70.0f;
    const float radius = 20.0f;
    const float margin_x = step_x / 2;
    ImGui::BeginChild("canvas", ImVec2(0, 0), true, ImGuiWindowFlags_HorizontalScrollbar);
    const ImVec2 origin = ImGui::GetCursorScreenPos();
    ImDrawList &draw = *ImGui::GetWindowDrawList();
    auto center = [&origin, &margin_x, &step_x, &step_y](const VisualNode &node) {
        return ImVec2(origin.x + margin_x + node.column * step_x,
                      origin.y + 32 + node.depth * step_y);
    };

    for (int index = 0; index < used; ++index) {
        const VisualNode &node = nodes[index];
        if (node.parent >= 0) {
            draw.AddLine(center(nodes[node.parent]), center(node), IM_COL32(120, 145, 165, 255),
                         2.0f);
        }
    }
    for (int index = 0; index < used; ++index) {
        const VisualNode &node = nodes[index];
        const ImVec2 point = center(node);
        const ImU32 color =
            node.key == selected_key ? IM_COL32(25, 133, 144, 255) : IM_COL32(40, 53, 69, 255);
        draw.AddCircleFilled(point, radius, color);
        draw.AddCircle(point, radius, IM_COL32(150, 215, 220, 255), 0, 1.5f);
        const auto label = std::to_string(node.key);
        const auto size = ImGui::CalcTextSize(label.c_str());
        draw.AddText(ImVec2(point.x - size.x / 2, point.y - size.y / 2), IM_COL32_WHITE,
                     label.c_str());
    }

    ImGui::Dummy(ImVec2(used * step_x, 76 + max_depth * step_y));
    ImGui::EndChild();
}
