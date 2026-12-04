#pragma once

#include <charconv>
#include <stdexcept>
#include <string_view>

template <class Integer> Integer parse_integer(std::string_view text) {
    if (text.empty()) {
        throw std::invalid_argument("Invalid number");
    }
    Integer value = 0;
    const auto *end = text.data() + text.size();
    const auto parsed = std::from_chars(text.data(), end, value);
    if (parsed.ec != std::errc{} || parsed.ptr != end) {
        throw std::invalid_argument("Invalid number");
    }
    return value;
}
