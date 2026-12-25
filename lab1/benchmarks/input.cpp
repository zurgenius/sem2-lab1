#include "input.h"

#include <algorithm>
#include <iterator>
#include <random>
#include <stdexcept>

void make_input(Input &input, int count) {
    if (count < 2 || count > max_count) {
        throw std::invalid_argument("Некорректный размер входных данных");
    }
    input.count = count;
    input.read_sum = 0;
    input.lower_sum = 0;
    input.upper_sum = 0;

    std::mt19937 random(42);
    for (int index = 0; index < count; ++index) {
        input.entries[index] = {2 * index, index + 1};
        input.updates[index] = {2 * index, count + index + 1};
        input.erase_order[index] = 2 * index;
    }
    std::shuffle(std::begin(input.entries), std::begin(input.entries) + count, random);
    std::shuffle(std::begin(input.updates), std::begin(input.updates) + count, random);
    std::shuffle(std::begin(input.erase_order), std::begin(input.erase_order) + count, random);

    std::uniform_int_distribution<int> entry_index(0, count - 1);
    std::uniform_int_distribution<int> bound_index(0, count - 2);
    std::uniform_int_distribution<int> parity(0, 1);
    for (int index = 0; index < query_count; ++index) {
        int hit = entry_index(random);
        input.hits[index] = 2 * hit;
        input.read_sum += hit + 1;
        input.misses[index] = 2 * entry_index(random) + 1;

        int bound = bound_index(random);
        int between = parity(random);
        input.bounds[index] = 2 * bound + between;
        input.lower_sum += bound + 1 + between;
        input.upper_sum += bound + 2;
    }
}
