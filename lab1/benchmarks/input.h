#pragma once

#include "avl_tree.h"

#include <cstdint>

const int max_count = 100000;
const int query_count = 4096;

struct Input {
    int count;
    AVLTree<int, int>::KeyValue entries[max_count];
    AVLTree<int, int>::KeyValue updates[max_count];
    int erase_order[max_count];
    int hits[query_count];
    int misses[query_count];
    int bounds[query_count];
    std::int64_t read_sum;
    std::int64_t lower_sum;
    std::int64_t upper_sum;
};

void make_input(Input &input, int count);
