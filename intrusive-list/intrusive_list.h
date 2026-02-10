#pragma once

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <type_traits>
#include <utility>

class ListHook {
public:
    bool IsLinked() const {
        return prev_ != nullptr;
    }

    void Unlink() {
        if (!IsLinked()) {
            return;
        }
        prev_->next_ = next_;
        next_->prev_ = prev_;
        prev_ = nullptr;
        next_ = nullptr;
    }

    ListHook(const ListHook&) = delete;
    ListHook& operator=(const ListHook&) = delete;
    ListHook(ListHook&&) = delete;
    ListHook& operator=(ListHook&&) = delete;

protected:
    ListHook() : prev_(nullptr), next_(nullptr) {
    }

    ~ListHook() {
        Unlink();
    }

    void LinkBefore(ListHook* other) {
        if (IsLinked()) {
            Unlink();
        }
        prev_ = other->prev_;
        next_ = other;
        other->prev_->next_ = this;
        other->prev_ = this;
    }

    template <class T>
    friend class List;

private:
    ListHook* prev_;
    ListHook* next_;
};

template <class T>
class List {
public:
    class Iterator {
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using iterator_concept = std::bidirectional_iterator_tag;
        using value_type = T;
        using difference_type = ptrdiff_t;
        using pointer = T*;
        using reference = T&;

        Iterator() = default;

        reference operator*() const {
            return *static_cast<pointer>(node_);
        }

        pointer operator->() const {
            return static_cast<pointer>(node_);
        }

        Iterator& operator++() {
            node_ = node_->next_;
            return *this;
        }

        Iterator operator++(int) {
            Iterator tmp = *this;
            ++(*this);
            return tmp;
        }

        Iterator& operator--() {
            node_ = node_->prev_;
            return *this;
        }

        Iterator operator--(int) {
            Iterator tmp = *this;
            --(*this);
            return tmp;
        }

        friend bool operator==(const Iterator& a, const Iterator& b) {
            return a.node_ == b.node_;
        }

        friend bool operator!=(const Iterator& a, const Iterator& b) {
            return !(a == b);
        }

    private:
        explicit Iterator(ListHook* node) : node_(node) {
        }

        ListHook* node_ = nullptr;

        friend class List;
    };

    List() {
        InitEmpty();
    }

    List(const List&) = delete;

    List(List&& other) {
        InitEmpty();
        MoveFrom(std::move(other));
    }

    ~List() {
        Clear();
    }

    List& operator=(const List&) = delete;

    List& operator=(List&& other) {
        if (this == &other) {
            return *this;
        }
        Clear();
        MoveFrom(std::move(other));
        return *this;
    }

    bool IsEmpty() const {
        return dummy_.next_ == &dummy_;
    }

    size_t Size() const {
        size_t cnt = 0;
        for (auto* cur = dummy_.next_; cur != &dummy_; cur = cur->next_) {
            ++cnt;
        }
        return cnt;
    }

    void PushBack(T* elem) {
        static_cast<ListHook*>(elem)->LinkBefore(&dummy_);
    }

    void PushFront(T* elem) {
        static_cast<ListHook*>(elem)->LinkBefore(dummy_.next_);
    }

    T& Front() {
        return *static_cast<T*>(dummy_.next_);
    }

    const T& Front() const {
        return *static_cast<const T*>(dummy_.next_);
    }

    T& Back() {
        return *static_cast<T*>(dummy_.prev_);
    }

    const T& Back() const {
        return *static_cast<const T*>(dummy_.prev_);
    }

    void PopBack() {
        dummy_.prev_->Unlink();
    }

    void PopFront() {
        dummy_.next_->Unlink();
    }

    Iterator Begin() {
        return Iterator(dummy_.next_);
    }

    Iterator End() {
        return Iterator(&dummy_);
    }

    Iterator IteratorTo(T* element) {
        return Iterator(static_cast<ListHook*>(element));
    }

private:
    void InitEmpty() {
        dummy_.prev_ = &dummy_;
        dummy_.next_ = &dummy_;
    }

    void Clear() {
        while (!IsEmpty()) {
            PopFront();
        }
        InitEmpty();
    }

    void MoveFrom(List&& other) {
        if (other.IsEmpty()) {
            InitEmpty();
            return;
        }

        ListHook* first = other.dummy_.next_;
        ListHook* last = other.dummy_.prev_;

        dummy_.next_ = first;
        dummy_.prev_ = last;

        first->prev_ = &dummy_;
        last->next_ = &dummy_;

        other.InitEmpty();
    }

private:
    ListHook dummy_;
};

template <class T>
typename List<T>::Iterator begin(List<T>& list) {
    return list.Begin();
}

template <class T>
typename List<T>::Iterator end(List<T>& list) {
    return list.End();
}
