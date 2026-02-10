#pragma once

#include <cstddef>
#include <string>
#include <vector>

class COWVector {
public:
    COWVector() : state_(new State()) {
    }

    ~COWVector() {
        Release();
    }

    COWVector(const COWVector& other) : state_(other.state_) {
        ++state_->ref_count;
    }

    COWVector& operator=(const COWVector& other) {
        if (this == &other) {
            return *this;
        }
        ++other.state_->ref_count;
        Release();
        state_ = other.state_;
        return *this;
    }

    size_t Size() const {
        return state_->data.size();
    }

    void Resize(size_t size) {
        if (size == state_->data.size()) {
            return;
        }
        DetachIfShared();
        state_->data.resize(size);
    }

    const std::string& Get(size_t at) const {
        return state_->data[at];
    }

    const std::string& Back() const {
        return state_->data.back();
    }

    void PushBack(const std::string& value) {
        DetachIfShared();
        state_->data.push_back(value);
    }

    void Set(size_t at, const std::string& value) {
        DetachIfShared();
        state_->data[at] = value;
    }

private:
    struct State {
        size_t ref_count = 1;
        std::vector<std::string> data;
    };

    State* state_ = nullptr;

    void Release() {
        if (!state_) {
            return;
        }
        if (--state_->ref_count == 0) {
            delete state_;
        }
        state_ = nullptr;
    }

    void DetachIfShared() {
        if (state_->ref_count == 1) {
            return;
        }
        State* fresh = new State();
        fresh->data = state_->data;
        --state_->ref_count;
        state_ = fresh;
    }
};
