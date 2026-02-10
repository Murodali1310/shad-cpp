#pragma once

#include <iterator>
#include <cstddef>
#include <algorithm>
#include <initializer_list>
#include <utility>

class Vector {
public:
    class Iterator {
    public:
        using iterator_category = std::contiguous_iterator_tag;
        using value_type = int;
        using difference_type = ptrdiff_t;
        using pointer = int*;
        using reference = int&;

        Iterator() = default;
        explicit Iterator(pointer ptr) : ptr_(ptr) {
        }

        reference operator*() const {
            return *ptr_;
        }

        pointer operator->() const {
            return ptr_;
        }

        Iterator& operator++() {
            ++ptr_;
            return *this;
        }

        Iterator operator++(int) {
            Iterator temp = *this;
            ++ptr_;
            return temp;
        }

        Iterator& operator--() {
            --ptr_;
            return *this;
        }

        Iterator operator--(int) {
            Iterator temp = *this;
            --ptr_;
            return temp;
        }

        Iterator& operator+=(difference_type n) {
            ptr_ += n;
            return *this;
        }

        Iterator& operator-=(difference_type n) {
            ptr_ -= n;
            return *this;
        }

        Iterator operator+(difference_type n) const {
            return Iterator(ptr_ + n);
        }

        friend Iterator operator+(difference_type n, const Iterator& it) {
            return Iterator(it.ptr_ + n);
        }

        Iterator operator-(difference_type n) const {
            return Iterator(ptr_ - n);
        }

        difference_type operator-(const Iterator& other) const {
            return ptr_ - other.ptr_;
        }

        reference operator[](difference_type n) const {
            return ptr_[n];
        }

        auto operator<=>(const Iterator&) const = default;

    private:
        pointer ptr_ = nullptr;
    };

    Vector() = default;

    explicit Vector(size_t size) : size_(size), capacity_(size) {
        if (size_ > 0) {
            data_ = new int[size_];
            std::fill(data_, data_ + size_, 0);
        }
    }

    Vector(std::initializer_list<int> list) : size_(list.size()), capacity_(list.size()) {
        if (size_ > 0) {
            data_ = new int[size_];
            std::copy(list.begin(), list.end(), data_);
        }
    }

    Vector(const Vector& other) : size_(other.size_), capacity_(other.size_) {
        if (size_ > 0) {
            data_ = new int[size_];
            std::copy(other.data_, other.data_ + size_, data_);
        }
    }

    Vector(Vector&& other) noexcept
        : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }

    Vector& operator=(const Vector& other) {
        if (this != &other) {
            int* new_data = nullptr;
            if (other.size_ > 0) {
                new_data = new int[other.size_];
                std::copy(other.data_, other.data_ + other.size_, new_data);
            }

            delete[] data_;
            data_ = new_data;
            size_ = other.size_;
            capacity_ = other.size_;
        }
        return *this;
    }

    Vector& operator=(Vector&& other) noexcept {
        if (this != &other) {
            delete[] data_;
            data_ = other.data_;
            size_ = other.size_;
            capacity_ = other.capacity_;

            other.data_ = nullptr;
            other.size_ = 0;
            other.capacity_ = 0;
        }
        return *this;
    }

    ~Vector() {
        delete[] data_;
    }

    int& operator[](size_t index) {
        return data_[index];
    }

    const int& operator[](size_t index) const {
        return data_[index];
    }

    size_t Size() const {
        return size_;
    }

    size_t Capacity() const {
        return capacity_;
    }

    void Swap(Vector& other) {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
    }

    void PushBack(int value) {
        if (size_ == capacity_) {
            size_t new_capacity = (capacity_ == 0) ? 1 : capacity_ * 2;
            Reserve(new_capacity);
        }
        data_[size_++] = value;
    }

    void PopBack() {
        if (size_ > 0) {
            --size_;
        }
    }

    void Clear() {
        size_ = 0;
    }

    void Reserve(size_t new_capacity) {
        if (new_capacity <= capacity_) {
            return;
        }

        int* new_data = new int[new_capacity];
        if (data_) {
            std::copy(data_, data_ + size_, new_data);
            delete[] data_;
        }

        data_ = new_data;
        capacity_ = new_capacity;
    }

    Iterator begin() {
        return Iterator(data_);
    }

    Iterator end() {
        return Iterator(data_ + size_);
    }

private:
    int* data_ = nullptr;
    size_t size_ = 0;
    size_t capacity_ = 0;
};
