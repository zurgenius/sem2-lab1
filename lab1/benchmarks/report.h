#pragma once

#include "measure.h"

std::string load_report_template();
void write_report(const std::string &page, Results &results);
