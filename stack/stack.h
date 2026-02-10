#pragma once

#include <cstddef>
#include <vector>
class Stack {
private:
    std::vector<int> st_;

public:
    void Push(int x) {
        st_.push_back(x);
    }

    bool Pop() {
        if (st_.empty()) {
            return false;
        }
        st_.pop_back();
        return true;
    }

    int Top() const {
        if (!st_.empty()) {
            return st_[st_.size() - 1];
        }
        return 0;
    }

    bool Empty() const {
        return st_.empty();
    }

    size_t Size() const {
        return st_.size();
    }
};
