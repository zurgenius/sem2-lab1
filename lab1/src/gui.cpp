#include "components.h"

#include <imgui.h>

void draw_lab1() {
    if (ImGui::BeginTabBar("lab1")) {
        if (ImGui::BeginTabItem("Словарь")) {
            draw_dictionary_panel();
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("AVL-дерево")) {
            draw_tree_panel();
            ImGui::EndTabItem();
        }
        ImGui::EndTabBar();
    }
}
