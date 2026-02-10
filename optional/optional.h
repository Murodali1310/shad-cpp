#pragma once

#include <utility>
#include <new>
#include <type_traits>
#include <exception>

class BadOptionalAccess : public std::exception {
public:
    const char* what() const noexcept override {
        return "Bad optional access";
    }
};

template <class T>
class Optional {
private:
    alignas(T) char data_[sizeof(T)];
    bool is_initialized_ = false;

    T* GetPtr() {
        return reinterpret_cast<T*>(data_);
    }

    const T* GetPtr() const {
        return reinterpret_cast<const T*>(data_);
    }

public:
    Optional() : is_initialized_(false) {
    }

    Optional(const T& value) {
        new (data_) T(value);
        is_initialized_ = true;
    }

    Optional(T&& value) {
        new (data_) T(std::move(value));
        is_initialized_ = true;
    }

    Optional(const Optional& other) {
        if (other.is_initialized_) {
            new (data_) T(*other.GetPtr());
            is_initialized_ = true;
        }
    }

    Optional(Optional&& other) {
        if (other.is_initialized_) {
            new (data_) T(std::move(*other.GetPtr()));
            is_initialized_ = true;
        }
    }

    ~Optional() {
        Reset();
    }

    Optional& operator=(const Optional& other) {
        if (!other.is_initialized_) {
            Reset();
        } else {
            if (is_initialized_) {
                *GetPtr() = *other.GetPtr();
            } else {
                new (data_) T(*other.GetPtr());
                is_initialized_ = true;
            }
        }
        return *this;
    }

    Optional& operator=(Optional&& other) {
        if (!other.is_initialized_) {
            Reset();
        } else {
            if (is_initialized_) {
                *GetPtr() = std::move(*other.GetPtr());
            } else {
                new (data_) T(std::move(*other.GetPtr()));
                is_initialized_ = true;
            }
        }
        return *this;
    }

    T& operator*() & {
        return *GetPtr();
    }

    const T& operator*() const& {
        return *GetPtr();
    }

    T&& operator*() && {
        return std::move(*GetPtr());
    }

    T* operator->() {
        return GetPtr();
    }

    const T* operator->() const {
        return GetPtr();
    }

    T& Value() & {
        if (!is_initialized_) {
            throw BadOptionalAccess();
        }
        return *GetPtr();
    }

    const T& Value() const& {
        if (!is_initialized_) {
            throw BadOptionalAccess();
        }
        return *GetPtr();
    }

    T&& Value() && {
        if (!is_initialized_) {
            throw BadOptionalAccess();
        }
        return std::move(*GetPtr());
    }

    bool HasValue() const {
        return is_initialized_;
    }

    void Reset() {
        if (is_initialized_) {
            GetPtr()->~T();
            is_initialized_ = false;
        }
    }
};
