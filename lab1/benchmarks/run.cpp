#include "run.h"
#include "experiments.h"

#include <cmath>
#include <memory>

void run_benchmarks(Results &results) {
    auto input = std::make_unique<Input>();
    for (int point = 0; point < 25; ++point) {
        int count = std::lround(100 * std::pow(1000, point / 24.0));
        make_input(*input, count);
        compare(results, "Вставка", count, add_dictionary, add_map, *input);
        compare(results, "Проверка наличия — попадание", query_count, contains_dictionary_hits,
                contains_map_hits, *input);
        compare(results, "Проверка наличия — промах", query_count, contains_dictionary_misses,
                contains_map_misses, *input);
        compare(results, "Чтение по ключу", query_count, get_dictionary, get_map, *input);
        compare(results, "Обновление", count, set_dictionary, set_map, *input);
        compare(results, "Удаление", count, remove_dictionary, remove_map, *input);
        compare(results, "Нижняя граница", query_count, lower_dictionary, lower_map, *input);
        compare(results, "Верхняя граница", query_count, upper_dictionary, upper_map, *input);
        compare(results, "Число записей", query_count, count_dictionary, count_map, *input);
        measure(results, "Число записей", "Контрольный цикл", query_count, count_control, *input);
        measure(results, "Вместимость через IDictionary", "TreeDictionary", query_count,
                capacity_dictionary, *input);
        measure(results, "Преобразование map", "AVLTree", count, map_tree, *input);
        measure(results, "Фильтрация where", "AVLTree", count, where_tree, *input);
        measure(results, "Свёртка reduce", "AVLTree", count, reduce_tree, *input);
    }
}
