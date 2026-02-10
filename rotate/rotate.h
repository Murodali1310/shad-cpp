#pragma once

#include <stdexcept>
#include <vector>
#include <cstddef>

void Reverse(std::vector<int>::iterator it_b, std::vector<int>::iterator it_e) {
    --it_e;
    int dop_pr;
    while (it_e - it_b >= 0) {
        dop_pr = *it_b;
        *it_b = *it_e;
        *it_e = dop_pr;
        ++it_b;
        --it_e;
    }
}
void Rotate(std::vector<int>* data, size_t shift) {
    if (shift == 0 || data->empty()) {
        return;
    }

    Reverse(data->begin(), data->end());
    Reverse(data->begin(), data->begin() + data->size() - shift);
    Reverse(data->begin() + data->size() - shift, data->end());
}
