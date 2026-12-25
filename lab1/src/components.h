#pragma once

#include "avl_tree.h"

struct GenerationForm {
    int count = 12;
    int minimum = 0;
    int maximum = 99;
    int seed = 42;

    bool draw();
};

void draw_dictionary_panel();
void draw_tree_panel();
void draw_tree(const AVLTree<int> &tree, int selected_key);
