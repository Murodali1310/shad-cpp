#pragma once
#include <stdexcept>

template <class Iterator, class Predicate>
Iterator Partition(Iterator first, Iterator last, Predicate pred) {
    while (first != last) {

        while (first != last && pred(*first)) {
            ++first;
        }

        while (first != last) {
            --last;
            if (pred(*last)) {
                break;
            }
        }
        if (last == first) {
            break;
        }
        auto it = *last;
        *last = *first;
        *first = it;

        ++first;
    }
    return first;
}
