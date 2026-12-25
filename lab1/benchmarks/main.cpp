#include "report.h"
#include "run.h"

#include <iostream>

int main() {
    try {
        const std::string page = load_report_template();
        Results results;
        run_benchmarks(results);
        write_report(page, results);
    } catch (const std::exception &error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
