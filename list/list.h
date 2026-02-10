#pragma once

#include <cstddef>
#include <iterator>
#include <utility>

template <class T>
class List {
private:
    struct NodeBase {
        NodeBase* prev = nullptr;
        NodeBase* next = nullptr;
    };

    struct Node : NodeBase {
        template <class U>
        explicit Node(U&& v) : value(std::forward<U>(v)) {
        }
        T value;
    };

    static void Unlink(NodeBase* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }

    static void LinkAfter(NodeBase* target, NodeBase* after) {
        after->prev = target;
        after->next = target->next;
        target->next->prev = after;
        target->next = after;
    }

    void InitEmpty() noexcept {
        dummy_.prev = &dummy_;
        dummy_.next = &dummy_;
        size_ = 0;
    }

    void Clear() noexcept {
        NodeBase* cur = dummy_.next;
        while (cur != &dummy_) {
            NodeBase* nxt = cur->next;
            Unlink(cur);
            delete static_cast<Node*>(cur);
            cur = nxt;
        }
        InitEmpty();
    }

    void MoveFrom(List&& other) noexcept {
        if (other.size_ == 0) {
            InitEmpty();
            return;
        }
        dummy_.next = other.dummy_.next;
        dummy_.prev = other.dummy_.prev;
        dummy_.next->prev = &dummy_;
        dummy_.prev->next = &dummy_;
        size_ = other.size_;
        other.InitEmpty();
    }

    void FixEnds() noexcept {
        dummy_.next->prev = &dummy_;
        dummy_.prev->next = &dummy_;
    }

public:
    class Iterator {
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;

        Iterator() = default;

        Iterator& operator++() {
            node_ = node_->next;
            return *this;
        }

        Iterator operator++(int) {
            Iterator tmp = *this;
            ++(*this);
            return tmp;
        }

        Iterator& operator--() {
            node_ = node_->prev;
            return *this;
        }

        Iterator operator--(int) {
            Iterator tmp = *this;
            --(*this);
            return tmp;
        }

        T& operator*() const {
            return static_cast<Node*>(node_)->value;
        }

        T* operator->() const {
            return &static_cast<Node*>(node_)->value;
        }

        bool operator==(const Iterator& other) const {
            return node_ == other.node_;
        }

        bool operator!=(const Iterator& other) const {
            return node_ != other.node_;
        }

    private:
        explicit Iterator(NodeBase* n) : node_(n) {
        }

        NodeBase* node_ = nullptr;

        friend class List;
    };

    class ConstIterator {
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = const T*;
        using reference = const T&;

        ConstIterator() = default;
        ConstIterator(const Iterator& it) : node_(it.node_) {
        }

        ConstIterator& operator++() {
            node_ = node_->next;
            return *this;
        }

        ConstIterator operator++(int) {
            ConstIterator tmp = *this;
            ++(*this);
            return tmp;
        }

        ConstIterator& operator--() {
            node_ = node_->prev;
            return *this;
        }

        ConstIterator operator--(int) {
            ConstIterator tmp = *this;
            --(*this);
            return tmp;
        }

        const T& operator*() const {
            return static_cast<const Node*>(node_)->value;
        }

        const T* operator->() const {
            return &static_cast<const Node*>(node_)->value;
        }

        bool operator==(const ConstIterator& other) const {
            return node_ == other.node_;
        }

        bool operator!=(const ConstIterator& other) const {
            return node_ != other.node_;
        }

    private:
        explicit ConstIterator(const NodeBase* n) : node_(n) {
        }

        const NodeBase* node_ = nullptr;

        friend class List;
    };

    List() noexcept {
        InitEmpty();
    }

    List(const List& other) {
        InitEmpty();
        for (auto it = other.Begin(); it != other.End(); ++it) {
            PushBack(*it);
        }
    }

    List(List&& other) noexcept {
        InitEmpty();
        MoveFrom(std::move(other));
    }

    ~List() {
        Clear();
    }

    List& operator=(const List& other) {
        if (this == &other) {
            return *this;
        }
        List tmp(other);
        Swap(tmp);
        return *this;
    }

    List& operator=(List&& other) noexcept {
        if (this == &other) {
            return *this;
        }
        Clear();
        MoveFrom(std::move(other));
        return *this;
    }

    bool IsEmpty() const {
        return size_ == 0;
    }

    size_t Size() const {
        return size_;
    }

    void PushBack(const T& v) {
        Node* n = new Node(v);
        LinkAfter(dummy_.prev, n);
        ++size_;
    }

    void PushBack(T&& v) {
        Node* n = new Node(std::move(v));
        LinkAfter(dummy_.prev, n);
        ++size_;
    }

    void PushFront(const T& v) {
        Node* n = new Node(v);
        LinkAfter(&dummy_, n);
        ++size_;
    }

    void PushFront(T&& v) {
        Node* n = new Node(std::move(v));
        LinkAfter(&dummy_, n);
        ++size_;
    }

    T& Front() {
        return static_cast<Node*>(dummy_.next)->value;
    }

    const T& Front() const {
        return static_cast<const Node*>(dummy_.next)->value;
    }

    T& Back() {
        return static_cast<Node*>(dummy_.prev)->value;
    }

    const T& Back() const {
        return static_cast<const Node*>(dummy_.prev)->value;
    }

    void PopBack() {
        if (size_ == 0) {
            return;
        }
        NodeBase* node = dummy_.prev;
        Unlink(node);
        delete static_cast<Node*>(node);
        --size_;
    }

    void PopFront() {
        if (size_ == 0) {
            return;
        }
        NodeBase* node = dummy_.next;
        Unlink(node);
        delete static_cast<Node*>(node);
        --size_;
    }

    void Erase(Iterator it) {
        if (it == End()) {
            return;
        }
        NodeBase* node = it.node_;
        Unlink(node);
        delete static_cast<Node*>(node);
        --size_;
    }

    Iterator Begin() {
        return Iterator(dummy_.next);
    }

    Iterator End() {
        return Iterator(&dummy_);
    }

    ConstIterator Begin() const {
        return ConstIterator(dummy_.next);
    }

    ConstIterator End() const {
        return ConstIterator(&dummy_);
    }

    void Swap(List& other) noexcept {
        if (this == &other) {
            return;
        }

        std::swap(dummy_.next, other.dummy_.next);
        std::swap(dummy_.prev, other.dummy_.prev);
        std::swap(size_, other.size_);

        if (size_ == 0) {
            dummy_.next = &dummy_;
            dummy_.prev = &dummy_;
        } else {
            FixEnds();
        }

        if (other.size_ == 0) {
            other.dummy_.next = &other.dummy_;
            other.dummy_.prev = &other.dummy_;
        } else {
            other.FixEnds();
        }
    }

private:
    NodeBase dummy_;
    size_t size_ = 0;
};

template <class T>
typename List<T>::Iterator begin(List<T>& list) {
    return list.Begin();
}

template <class T>
typename List<T>::Iterator end(List<T>& list) {
    return list.End();
}

template <class T>
typename List<T>::ConstIterator begin(const List<T>& list) {
    return list.Begin();
}

template <class T>
typename List<T>::ConstIterator end(const List<T>& list) {
    return list.End();
}
