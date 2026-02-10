#pragma once

template <class Iterator, class T>
Iterator FindLast(Iterator first, Iterator last, const T& value) {
    Iterator current = last;

    while (current != first) {
        --current;
        if (*current == value) {
            return current;
        }
    }
    return last;
}
