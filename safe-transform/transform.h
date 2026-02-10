#pragma once

#include <deque>
#include <iterator>
#include <utility>

template <class It, class Pred, class Func>
void TransformIf(It first, It last, Pred p, Func f) {
    using T = typename std::iterator_traits<It>::value_type;
    using LogEntry = std::pair<It, T>;

    std::deque<LogEntry> log;

    bool copy_failed = false;

    for (It it = first; it != last; ++it) {
        bool need_transform = false;

        try {
            need_transform = p(*it);
        } catch (...) {
            if (!copy_failed) {
                for (auto& entry : log) {
                    try {
                        *entry.first = entry.second;
                    } catch (...) {
                    }
                }
            }
            throw;
        }

        if (!need_transform) {
            continue;
        }

        if (!copy_failed) {
            try {
                log.emplace_back(it, *it);
            } catch (...) {
                copy_failed = true;
            }
        }

        try {
            f(*it);
        } catch (...) {
            if (!copy_failed) {
                for (auto& entry : log) {
                    try {
                        *entry.first = entry.second;
                    } catch (...) {
                    }
                }
            }
            throw;
        }
    }
}
