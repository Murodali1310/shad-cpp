#pragma once

#include <cstddef>
#include <initializer_list>
#include <algorithm>
#include <utility>

class Deque {
public:
    static const size_t kBlockSize = 512 / sizeof(int);

    Deque() = default;

    explicit Deque(size_t size) {
        for (size_t i = 0; i < size; ++i) {
            PushBack(0);
        }
    }

    Deque(std::initializer_list<int> list) {
        for (int value : list) {
            PushBack(value);
        }
    }

    Deque(const Deque& other) {
        for (size_t i = 0; i < other.Size(); ++i) {
            PushBack(other[i]);
        }
    }

    Deque(Deque&& other) noexcept {
        Swap(other);
    }

    Deque& operator=(const Deque& other) {
        if (this != &other) {
            Deque temp(other);
            Swap(temp);
        }
        return *this;
    }

    Deque& operator=(Deque&& other) noexcept {
        if (this != &other) {
            Clear();
            Swap(other);
        }
        return *this;
    }

    ~Deque() {
        Clear();
        delete[] map_;
    }

    void Swap(Deque& other) {
        std::swap(map_, other.map_);
        std::swap(map_size_, other.map_size_);
        std::swap(first_block_, other.first_block_);
        std::swap(first_idx_, other.first_idx_);
        std::swap(size_, other.size_);
    }

    void PushBack(int value) {
        if (map_size_ == 0) {
            InitMap();
        }

        size_t current_tail_idx = first_idx_ + size_;
        size_t block_offset = current_tail_idx / kBlockSize;
        size_t idx_in_block = current_tail_idx % kBlockSize;
        size_t target_block = first_block_ + block_offset;

        if (target_block >= map_size_) {
            ExpandMap();
            target_block = first_block_ + (first_idx_ + size_) / kBlockSize;
        }

        if (map_[target_block] == nullptr) {
            map_[target_block] = new int[kBlockSize];
        }

        map_[target_block][idx_in_block] = value;
        ++size_;
    }

    void PushFront(int value) {
        if (map_size_ == 0) {
            InitMap();
        }

        if (first_idx_ > 0) {
            --first_idx_;
        } else {
            if (first_block_ == 0) {
                ExpandMap();
            }
            --first_block_;
            first_idx_ = kBlockSize - 1;
        }

        if (map_[first_block_] == nullptr) {
            map_[first_block_] = new int[kBlockSize];
        }

        map_[first_block_][first_idx_] = value;
        ++size_;
    }

    void PopBack() {
        if (size_ == 0) {
            return;
        }

        --size_;

        if (size_ == 0) {
            delete[] map_[first_block_];
            map_[first_block_] = nullptr;
            first_idx_ = 0;
            if (map_size_ > 0) {
                first_block_ = map_size_ / 2;
            }
            return;
        }

        size_t tail_idx = first_idx_ + size_;
        size_t block_offset = tail_idx / kBlockSize;
        size_t idx_in_block = tail_idx % kBlockSize;
        size_t target_block = first_block_ + block_offset;

        if (idx_in_block == 0) {
            delete[] map_[target_block];
            map_[target_block] = nullptr;
        }
    }

    void PopFront() {
        if (size_ == 0) {
            return;
        }

        if (size_ == 1) {
            delete[] map_[first_block_];
            map_[first_block_] = nullptr;
            size_ = 0;
            first_idx_ = 0;
            if (map_size_ > 0) {
                first_block_ = map_size_ / 2;
            }
            return;
        }

        ++first_idx_;
        --size_;

        if (first_idx_ == kBlockSize) {
            delete[] map_[first_block_];
            map_[first_block_] = nullptr;

            ++first_block_;
            first_idx_ = 0;
        }
    }

    int& operator[](size_t index) {
        size_t actual_pos = first_idx_ + index;
        size_t block = first_block_ + actual_pos / kBlockSize;
        size_t offset = actual_pos % kBlockSize;
        return map_[block][offset];
    }

    const int& operator[](size_t index) const {
        size_t actual_pos = first_idx_ + index;
        size_t block = first_block_ + actual_pos / kBlockSize;
        size_t offset = actual_pos % kBlockSize;
        return map_[block][offset];
    }

    size_t Size() const {
        return size_;
    }

    void Clear() {
        if (map_) {
            if (size_ > 0) {
                size_t last_idx = first_idx_ + size_ - 1;
                size_t last_block_offset = last_idx / kBlockSize;
                size_t end_block = first_block_ + last_block_offset;

                for (size_t i = first_block_; i <= end_block; ++i) {
                    delete[] map_[i];
                    map_[i] = nullptr;
                }
            }
        }
        size_ = 0;
        first_idx_ = 0;
        if (map_size_ > 0) {
            first_block_ = map_size_ / 2;
        } else {
            first_block_ = 0;
        }
    }

private:
    int** map_ = nullptr;
    size_t map_size_ = 0;

    size_t first_block_ = 0;
    size_t first_idx_ = 0;
    size_t size_ = 0;

    void InitMap() {
        map_size_ = 2;
        map_ = new int*[map_size_];
        map_[0] = nullptr;
        map_[1] = nullptr;
        first_block_ = 1;
        first_idx_ = 0;
    }

    void ExpandMap() {
        size_t new_size = std::max<size_t>(2, map_size_ * 2);
        int** new_map = new int*[new_size];

        for (size_t i = 0; i < new_size; ++i) {
            new_map[i] = nullptr;
        }

        size_t blocks_used = 0;
        if (size_ > 0) {
            size_t last_idx = first_idx_ + size_ - 1;
            blocks_used = (last_idx / kBlockSize) + 1;
        }

        size_t new_first_block = (new_size - blocks_used) / 2;

        for (size_t i = 0; i < blocks_used; ++i) {
            new_map[new_first_block + i] = map_[first_block_ + i];
        }

        delete[] map_;
        map_ = new_map;
        map_size_ = new_size;
        first_block_ = new_first_block;
    }
};
