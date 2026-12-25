#include "components.h"

#include <imgui.h>

bool GenerationForm::draw() {
    ImGui::InputInt("Количество", &count);
    ImGui::InputInt("Минимальный ключ", &minimum);
    ImGui::InputInt("Максимальный ключ", &maximum);
    ImGui::InputInt("Зерно генератора", &seed);
    return ImGui::Button("Заполнить случайно");
}
