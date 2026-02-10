#pragma once

#include <type_traits>
#include <concepts>
#include <utility>
#include <typeinfo>
#include <new>

template <class T>
concept NotAny = !std::same_as<std::remove_cvref_t<T>, class Any>;

class Any {
private:
    struct StorageBase {
        virtual ~StorageBase() = default;
        virtual StorageBase* Clone() const = 0;
        virtual const std::type_info& GetType() const = 0;
    };

    template <typename T>
    struct StorageImpl : StorageBase {
        T value;

        template <typename U>
        StorageImpl(U&& v) : value(std::forward<U>(v)) {
        }

        StorageBase* Clone() const override {
            return new StorageImpl<T>(value);
        }

        const std::type_info& GetType() const override {
            return typeid(T);
        }
    };

    StorageBase* storage_ = nullptr;

public:
    Any() : storage_(nullptr) {
    }

    template <NotAny T>
    Any(T&& value) {
        using DecayedT = std::decay_t<T>;
        storage_ = new StorageImpl<DecayedT>(std::forward<T>(value));
    }

    Any(const Any& other) {
        if (other.storage_) {
            storage_ = other.storage_->Clone();
        } else {
            storage_ = nullptr;
        }
    }

    Any(Any&& other) {
        storage_ = other.storage_;
        other.storage_ = nullptr;
    }

    Any& operator=(const Any& other) {
        if (this != &other) {
            Any(other).Swap(*this);
        }
        return *this;
    }

    Any& operator=(Any&& other) {
        if (this != &other) {
            Any(std::move(other)).Swap(*this);
        }
        return *this;
    }

    ~Any() {
        delete storage_;
    }

    bool Empty() const {
        return storage_ == nullptr;
    }

    void Clear() {
        delete storage_;
        storage_ = nullptr;
    }

    void Swap(Any& other) {
        std::swap(storage_, other.storage_);
    }

    template <class T>
    const T& GetValue() const {
        if (!storage_) {
            throw std::bad_cast();
        }
        if (storage_->GetType() != typeid(T)) {
            throw std::bad_cast();
        }
        return static_cast<StorageImpl<T>*>(storage_)->value;
    }
};
