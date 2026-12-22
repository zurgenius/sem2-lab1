#include "helpers.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <locale>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>

void keep_address(const void*) {}

const IDictionary<int, int>& dictionary_interface(const IDictionary<int, int>& dictionary) {
    return dictionary;
}

int main() {
    try {
        std::ifstream file("benchmarks/report.html");
        if (!file) {
            throw std::runtime_error("Не удалось открыть шаблон benchmarks/report.html");
        }
        std::string report((std::istreambuf_iterator<char>(file)), {});
        const std::string_view marker = "<!-- RESULTS -->";
        const std::size_t position = report.find(marker);
        if (position == std::string::npos) {
            throw std::runtime_error("В шаблоне нет маркера результатов");
        }

        std::ostringstream rows;
        rows.imbue(std::locale::classic());
        rows << std::fixed << std::setprecision(3);
        for (const Measurement& item : run_benchmarks()) {
            rows << "<tr><th scope=\"row\">" << item.operation << "</th><td>" << item.model
                 << "</td><td>" << item.count << "</td><td>" << item.operations << "</td><td>"
                 << item.median_ns << "</td><td>" << item.minimum_ns << "</td><td>"
                 << item.maximum_ns << "</td></tr>\n";
        }
        report.replace(position, marker.size(), rows.str());
        std::cout << report;
        if (!std::cout.flush()) {
            throw std::runtime_error("Не удалось записать отчёт");
        }
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
