#pragma once

#include <algorithm>
#include <cstring>
#include <string>

class StringView {
public:
    StringView(const std::string& s, size_t pos = 0, size_t len = std::string::npos) {
        if (pos >= s.size()) {
            data_ = s.data() + s.size();
            size_ = 0;
        } else {
            data_ = s.data() + pos;
            size_ = std::min(len, s.size() - pos);
        }
    }

    StringView(const char* c_str) : data_(c_str), size_(std::strlen(c_str)) {
    }

    StringView(const char* data, size_t size) : data_(data), size_(size) {
    }

    char operator[](size_t i) const {
        return data_[i];
    }

    const char* Data() const {
        return data_;
    }

    size_t Size() const {
        return size_;
    }

private:
    const char* data_;
    size_t size_;
};
