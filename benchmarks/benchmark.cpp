#include "binary_search_tree.h"
#include "helpers.h"
#include "utils.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <numeric>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string_view>

namespace {
volatile std::size_t observed = 0;

std::string encode(int value) { return std::to_string(value); }

void fill(BinarySearchTree<int>& tree, const std::vector<int>& keys) {
    for (int key : keys) tree.insert(key);
}

std::vector<Measurement> run_benchmarks(const std::vector<int>& sizes, int repeats) {
    std::vector<Measurement> results;
    for (int count : sizes) {
        std::vector<int> keys(count);
        std::iota(keys.begin(), keys.end(), 0);
        std::mt19937 random(42);
        std::shuffle(keys.begin(), keys.end(), random);
        BinarySearchTree<int> source;
        fill(source, keys);
        const std::string text = source.to_string(encode);

        results.push_back(measure("Вставка", count, repeats, [&] {
            BinarySearchTree<int> tree;
            return elapsed([&] { for (int key : keys) tree.insert(key); observed = tree.get_size(); });
        }));
        results.push_back(measure("Поиск", count, repeats, [&] {
            return elapsed([&] { std::size_t found = 0; for (int key : keys) found += source.contains(key); observed = found; });
        }));
        results.push_back(measure("Удаление", count, repeats, [&] {
            BinarySearchTree<int> tree;
            fill(tree, keys);
            return elapsed([&] { for (int key : keys) tree.erase(key); observed = tree.get_size(); });
        }));
        results.push_back(measure("Свёртка reduce", count, repeats, [&] {
            return elapsed([&] { observed = source.reduce([](int value, std::size_t sum) { return sum + value; }, std::size_t{0}); });
        }));
        results.push_back(measure("Преобразование map", count, repeats, [&] {
            return elapsed([&] { auto result = source.map([](int value) { return value + 1; }); observed = result.get_size(); });
        }));
        results.push_back(measure("Фильтрация where", count, repeats, [&] {
            return elapsed([&] { auto result = source.where([](int value) { return value % 2 == 0; }); observed = result.get_size(); });
        }));
        results.push_back(measure("Запись в строку", count, repeats, [&] {
            return elapsed([&] { auto output = source.to_string(encode); observed = output.size(); });
        }));
        results.push_back(measure("Чтение из строки", count, repeats, [&] {
            return elapsed([&] { auto result = BinarySearchTree<int>::from_string(text, parse_integer<int>); observed = result.get_size(); });
        }));
    }
    return results;
}
}

int main() {
    try {
        const std::vector<int> sizes{1000, 10000, 100000};
        constexpr int repeats = 3;
        std::ifstream file("benchmarks/report.html");
        if (!file) throw std::runtime_error("Не удалось открыть шаблон benchmarks/report.html");
        std::string report((std::istreambuf_iterator<char>(file)), {});
        constexpr std::string_view marker = "<!-- RESULTS -->";
        auto position = report.find(marker);
        if (position == std::string::npos) throw std::runtime_error("В шаблоне нет маркера результатов");
        std::ostringstream rows;
        rows << std::fixed << std::setprecision(6);
        for (const auto& item : run_benchmarks(sizes, repeats)) {
            rows << "<tr data-operation=\"" << item.operation << "\" data-count=\"" << item.count
                 << "\" data-median=\"" << item.median_ms << "\"><th>" << item.operation << "</th><td>"
                 << item.count << "</td><td>" << item.median_ms << "</td><td>" << item.minimum_ms
                 << "</td><td>" << item.maximum_ms << "</td></tr>\n";
        }
        report.replace(position, marker.size(), rows.str());
        std::cout << report;
        if (!std::cout.flush()) throw std::runtime_error("Не удалось записать отчёт");
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
