#pragma once

#include <stdexcept>

template <class Iterator>
Iterator LocalMax(Iterator first, Iterator last) {
    if (first == last) {
        return last;
    }

    Iterator next = first;
    ++next;

    if (next == last) {
        return first;
    }

    if (*next < *first) {
        return first;
    }

    Iterator prev = first;
    Iterator current = next;

    while (current != last) {
        Iterator next_neighbor = current;
        ++next_neighbor;

        if (*prev < *current) {
            if (next_neighbor == last || *next_neighbor < *current) {
                return current;
            }
        }

        prev = current;
        current = next_neighbor;
    }

    return last;
}
