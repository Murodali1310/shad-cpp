#pragma once

#include <string>
#include <stdexcept>

std::string Rle(const std::string& input) {
    if (input.empty()) {
        return {};
    }
    std::string res;
    res.reserve(input.size());
    char kar = input[0];
    std::size_t count = 1;
    for (std::size_t i = 1; i < input.size(); ++i) {
        if (input[i] == kar) {
            ++count;
        } else {
            res.push_back(kar);
            if (count > 1) {
                res += std::to_string(count);
            }
            kar = input[i];
            count = 1;
        }
    }
    res.push_back(kar);
    if (count > 1) {
        res += std::to_string(count);
    }
    return res;
}
