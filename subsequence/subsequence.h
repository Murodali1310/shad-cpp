#pragma once

#include <utility>
#include <iterator>

template <class It, class Pred>
std::pair<It, It> GetLongestSubsequence(It first, It last, Pred pred) {
    if (first == last) {
        return {last, last};
    }

    It best_start = last;
    size_t best_len = 0;

    It curr_start = first;
    size_t curr_len = 1;

    It prev = first;
    It curr = first;
    ++curr;

    while (curr != last) {
        if (pred(*prev, *curr)) {
            ++curr_len;
        } else {
            if (curr_len > best_len && curr_len > 1) {
                best_len = curr_len;
                best_start = curr_start;
            }
            curr_len = 1;
            curr_start = curr;
        }
        prev = curr;
        ++curr;
    }

    if (curr_len > best_len && curr_len > 1) {
        best_len = curr_len;
        best_start = curr_start;
    }

    if (best_len < 2) {
        return {last, last};
    }

    It best_end = best_start;
    std::advance(best_end, best_len);

    return {best_start, best_end};
}
