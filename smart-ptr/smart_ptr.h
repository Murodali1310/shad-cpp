#pragma once

#include <string>

struct ControlBlock {
    size_t shared_count = 0;
    size_t weak_count = 0;
};

class WeakPtr;

class SharedPtr {
public:
    SharedPtr() : ptr_(nullptr), cb_(nullptr) {
    }

    explicit SharedPtr(std::string* ptr) : ptr_(ptr) {
        if (ptr_) {
            cb_ = new ControlBlock{1, 0};
        } else {
            cb_ = nullptr;
        }
    }

    SharedPtr(const SharedPtr& other) : ptr_(other.ptr_), cb_(other.cb_) {
        if (cb_) {
            cb_->shared_count++;
        }
    }

    SharedPtr(SharedPtr&& other) noexcept : ptr_(other.ptr_), cb_(other.cb_) {
        other.ptr_ = nullptr;
        other.cb_ = nullptr;
    }

    ~SharedPtr() {
        Release();
    }

    SharedPtr& operator=(const SharedPtr& other) {
        if (this != &other) {
            Release();
            ptr_ = other.ptr_;
            cb_ = other.cb_;
            if (cb_) {
                cb_->shared_count++;
            }
        }
        return *this;
    }

    SharedPtr& operator=(SharedPtr&& other) noexcept {
        if (this != &other) {
            Release();
            ptr_ = other.ptr_;
            cb_ = other.cb_;
            other.ptr_ = nullptr;
            other.cb_ = nullptr;
        }
        return *this;
    }

    void Reset(std::string* ptr = nullptr) {
        Release();
        ptr_ = ptr;
        if (ptr_) {
            cb_ = new ControlBlock{1, 0};
        } else {
            cb_ = nullptr;
        }
    }

    std::string* Get() const {
        return ptr_;
    }

    std::string& operator*() const {
        return *ptr_;
    }

    std::string* operator->() const {
        return ptr_;
    }

    explicit SharedPtr(const WeakPtr& ptr);

private:
    void Release() {
        if (!cb_) {
            return;
        }

        cb_->shared_count--;
        if (cb_->shared_count == 0) {
            delete ptr_;
            if (cb_->weak_count == 0) {
                delete cb_;
            }
        }
        ptr_ = nullptr;
        cb_ = nullptr;
    }

    friend class WeakPtr;

    std::string* ptr_;
    ControlBlock* cb_;
};

class WeakPtr {
public:
    WeakPtr() : ptr_(nullptr), cb_(nullptr) {
    }

    WeakPtr(const SharedPtr& other) : ptr_(other.ptr_), cb_(other.cb_) {
        if (cb_) {
            cb_->weak_count++;
        }
    }

    WeakPtr(const WeakPtr& other) : ptr_(other.ptr_), cb_(other.cb_) {
        if (cb_) {
            cb_->weak_count++;
        }
    }

    WeakPtr(WeakPtr&& other) noexcept : ptr_(other.ptr_), cb_(other.cb_) {
        other.ptr_ = nullptr;
        other.cb_ = nullptr;
    }

    ~WeakPtr() {
        Release();
    }

    WeakPtr& operator=(const WeakPtr& other) {
        if (this != &other) {
            Release();
            ptr_ = other.ptr_;
            cb_ = other.cb_;
            if (cb_) {
                cb_->weak_count++;
            }
        }
        return *this;
    }

    WeakPtr& operator=(WeakPtr&& other) noexcept {
        if (this != &other) {
            Release();
            ptr_ = other.ptr_;
            cb_ = other.cb_;
            other.ptr_ = nullptr;
            other.cb_ = nullptr;
        }
        return *this;
    }

    bool IsExpired() const {
        return !cb_ || cb_->shared_count == 0;
    }

    SharedPtr Lock() const {
        if (IsExpired()) {
            return SharedPtr{};
        }
        SharedPtr temp;
        temp.ptr_ = ptr_;
        temp.cb_ = cb_;
        if (temp.cb_) {
            temp.cb_->shared_count++;
        }
        return temp;
    }

private:
    void Release() {
        if (!cb_) {
            return;
        }

        cb_->weak_count--;
        if (cb_->shared_count == 0 && cb_->weak_count == 0) {
            delete cb_;
        }
        ptr_ = nullptr;
        cb_ = nullptr;
    }

    friend class SharedPtr;

    std::string* ptr_;
    ControlBlock* cb_;
};

inline SharedPtr::SharedPtr(const WeakPtr& ptr) {
    if (ptr.IsExpired()) {
        ptr_ = nullptr;
        cb_ = nullptr;
    } else {
        ptr_ = ptr.ptr_;
        cb_ = ptr.cb_;
        if (cb_) {
            cb_->shared_count++;
        }
    }
}
