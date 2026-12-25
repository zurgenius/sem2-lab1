#include "report.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <locale>
#include <stdexcept>

namespace {
const std::string results_marker = "<!-- RESULTS -->";
const std::string charts_marker = "<!-- CHARTS -->";

std::string read_file(const std::string &path) {
    std::ifstream file(path);
    if (!file) {
        throw std::runtime_error("Не удалось открыть " + path);
    }
    std::string content;
    std::string line;
    while (std::getline(file, line)) {
        content += line + '\n';
    }
    if (file.bad() || !file.eof()) {
        throw std::runtime_error("Не удалось прочитать " + path);
    }
    if (content.find_first_not_of(" \t\r\n") == std::string::npos) {
        throw std::runtime_error("Пустой файл " + path);
    }
    return content;
}

std::size_t marker_position(const std::string &page, const std::string &marker) {
    const auto position = page.find(marker);
    if (position == std::string::npos ||
        page.find(marker, position + marker.size()) != std::string::npos) {
        throw std::runtime_error("Ожидался один маркер " + marker + " в шаблоне отчёта");
    }
    return position;
}
} // namespace

std::string load_report_template() {
    std::string page = read_file("benchmarks/report.html");
    const auto charts = marker_position(page, charts_marker);
    page.replace(charts, charts_marker.size(), read_file("benchmarks/charts.js"));
    marker_position(page, results_marker);
    return page;
}

void write_report(const std::string &page, Results &results) {
    const auto position = marker_position(page, results_marker);
    std::cout.imbue(std::locale::classic());
    std::cout << page.substr(0, position) << std::fixed << std::setprecision(3);
    while (results.get_length() > 0) {
        const Measurement &item = results.get_first();
        std::cout << "<tr><th scope=\"row\">" << item.operation << "</th><td>" << item.model
                  << "</td><td>" << item.count << "</td><td>" << item.operations << "</td><td>"
                  << item.median_ns << "</td><td>" << item.minimum_ns << "</td><td>"
                  << item.maximum_ns << "</td></tr>\n";
        results.pop_front();
    }
    std::cout << page.substr(position + results_marker.size());
    if (!std::cout.flush()) {
        throw std::runtime_error("Не удалось записать отчёт");
    }
}
