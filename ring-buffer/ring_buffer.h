#pragma once

#include <cstddef>
#include <vector>

class RingBuffer {
private:
    std::vector<int> buffer_;
    size_t head_ = 0;
    size_t tail_ = 0;
    size_t size_ = 0;

public:
    explicit RingBuffer(size_t capacity) {
        buffer_.resize(capacity);
    }

    size_t Size() const {
        return size_;
    }

    bool Empty() const {
        return size_ == 0;
    }

    bool TryPush(int element) {
        if (buffer_.size() == size_) {
            return false;
        }
        ++size_;
        buffer_[head_] = element;
        head_ = (head_ + 1) % buffer_.size();
        return true;
    }

    bool TryPop(int* element) {
        if (Empty()) {
            return false;
        }
        --size_;
        *element = buffer_[tail_];
        tail_ = (tail_ + 1) % buffer_.size();
        return true;
    }
};
