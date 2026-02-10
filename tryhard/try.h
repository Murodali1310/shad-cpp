#pragma once

#include <exception>
#include <optional>
#include <stdexcept>
#include <system_error>
#include <type_traits>
#include <utility>

namespace tag {

inline constexpr struct Exception {
} kEx;

}  // namespace tag

template <class T>
class Try;

template <>
class Try<void>;

template <class T>
class Try {
public:
    Try() = default;

    Try(const T& value) : value_(value) {
    }

    Try(T&& value) : value_(std::move(value)) {
    }

    template <class E>
    Try(tag::Exception, E&& error) {
        using Decayed = std::decay_t<E>;
        if constexpr (std::is_same_v<Decayed, std::exception_ptr>) {
            error_ = std::forward<E>(error);
        } else {
            error_ = std::make_exception_ptr(std::forward<E>(error));
        }
    }

    Try(const Try&) = delete;
    Try(Try&&) = delete;
    Try& operator=(const Try&) = delete;
    Try& operator=(Try&&) = delete;

    const T& Value() const {
        if (error_) {
            std::rethrow_exception(error_);
        }
        if (!value_) {
            throw std::runtime_error{"Object is empty"};
        }
        return *value_;
    }

    void Throw() const {
        if (error_) {
            std::rethrow_exception(error_);
        }
        throw std::runtime_error{"No exception"};
    }

    bool IsFailed() const {
        return static_cast<bool>(error_);
    }

private:
    std::optional<T> value_;
    std::exception_ptr error_;
};

template <>
class Try<void> {
public:
    Try() = default;

    template <class E>
    Try(tag::Exception, E&& error) {
        using Decayed = std::decay_t<E>;
        if constexpr (std::is_same_v<Decayed, std::exception_ptr>) {
            error_ = std::forward<E>(error);
        } else {
            error_ = std::make_exception_ptr(std::forward<E>(error));
        }
    }

    Try(const Try&) = delete;
    Try(Try&&) = delete;
    Try& operator=(const Try&) = delete;
    Try& operator=(Try&&) = delete;

    void Throw() const {
        if (error_) {
            std::rethrow_exception(error_);
        }
        throw std::runtime_error{"No exception"};
    }

    bool IsFailed() const {
        return static_cast<bool>(error_);
    }

private:
    std::exception_ptr error_;
};

template <class Function, class... Args>
auto TryRun(Function func, Args&&... args) {
    using ReturnType = decltype(func(std::forward<Args>(args)...));

    if constexpr (std::is_void_v<ReturnType>) {
        try {
            func(std::forward<Args>(args)...);
            return Try<void>{};
        } catch (const std::exception&) {
            auto p = std::current_exception();
            return Try<void>{tag::kEx, p};
        } catch (const char* msg) {
            return Try<void>{tag::kEx, std::runtime_error{msg}};
        } catch (int code) {
            return Try<void>{tag::kEx, std::system_error{code, std::generic_category()}};
        } catch (...) {
            return Try<void>{tag::kEx, std::runtime_error{"Unknown exception"}};
        }
    } else {
        try {
            ReturnType result = func(std::forward<Args>(args)...);
            return Try<ReturnType>{std::move(result)};
        } catch (const std::exception&) {
            auto p = std::current_exception();
            return Try<ReturnType>{tag::kEx, p};
        } catch (const char* msg) {
            return Try<ReturnType>{tag::kEx, std::runtime_error{msg}};
        } catch (int code) {
            return Try<ReturnType>{tag::kEx, std::system_error{code, std::generic_category()}};
        } catch (...) {
            return Try<ReturnType>{tag::kEx, std::runtime_error{"Unknown exception"}};
        }
    }
}
