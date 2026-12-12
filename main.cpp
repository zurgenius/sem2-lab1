#include "gui.h"

#include <iostream>
#include <string_view>

void draw_lab1();
void draw_lab2();

int main(int argc, char* argv[]) {
    if (argc == 2) {
        const std::string_view lab = argv[1];
        if (lab == "lab1") {
            return run_gui("ЛР-1: Словарь и AVL-дерево", draw_lab1);
        }
        if (lab == "lab2") {
            return run_gui("ЛР-2: Индекс студентов", draw_lab2);
        }
    }

    std::cerr << "Использование: " << argv[0] << " <lab1|lab2>\n";
    return 2;
}
