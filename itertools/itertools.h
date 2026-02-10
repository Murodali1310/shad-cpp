#pragma once

#include <cstddef>
#include <utility>

template <class Iterator>
class Sequence {
public:
    Sequence(Iterator begin, Iterator end) : begin_{begin}, end_{end} {
    }
    Iterator begin() const {
        return begin_;
    }
    Iterator end() const {
        return end_;
    }

private:
    Iterator begin_, end_;
};

template <class Iterator>
class RepeatIterator {
public:
    RepeatIterator(Iterator begin, Iterator end, size_t count = 0)
        : begin_{begin}, it_{begin}, end_{end}, count_{count} {
    }

    RepeatIterator& operator++() {
        if (!(++it_ != end_)) {
            ++count_;
            it_ = begin_;
        }
        return *this;
    }

    auto operator*() const {
        return *it_;
    }

    bool operator==(const RepeatIterator& rhs) const = default;

private:
    Iterator begin_, it_, end_;
    size_t count_;
};

auto Repeat(const auto& sequence, size_t n) {
    auto begin = sequence.begin();
    auto end = sequence.end();
    if (n && (begin != end)) {
        return Sequence{RepeatIterator{begin, end}, RepeatIterator{begin, end, n}};
    } else {
        return Sequence{RepeatIterator{end, end}, RepeatIterator{end, end}};
    }
}

template <class T>
class RangeIterator {
public:
    using value_type = T;

    RangeIterator(T cur, T to, T step, bool is_end = false)
        : cur_{cur}, to_{to}, step_{step}, is_end_{is_end} {
        if (cur_ >= to_) {
            is_end_ = true;
        }
    }

    RangeIterator& operator++() {
        cur_ += step_;
        if (cur_ >= to_) {
            is_end_ = true;
        }
        return *this;
    }

    T operator*() const {
        return cur_;
    }

    bool operator!=(const RangeIterator& rhs) const {
        return is_end_ != rhs.is_end_ || (!is_end_ && cur_ != rhs.cur_);
    }

private:
    T cur_, to_, step_;
    bool is_end_;
};

template <class T>
auto Range(T from, T to, T step) {
    if (!(from < to)) {
        auto e = RangeIterator<T>(to, to, step, true);
        return Sequence{e, e};
    }
    auto b = RangeIterator<T>(from, to, step, false);
    auto e = RangeIterator<T>(from, to, step, true);
    return Sequence{b, e};
}

template <class T>
auto Range(T from, T to) {
    return Range(from, to, T{1});
}

template <class T>
auto Range(T to) {
    return Range(T{0}, to, T{1});
}

template <class It1, class It2>
class ZipIterator {
public:
    ZipIterator(It1 b1, It1 e1, It2 b2, It2 e2, bool is_end = false)
        : it1_{b1}, end1_{e1}, it2_{b2}, end2_{e2}, is_end_{is_end} {
        if (!(it1_ != end1_) || !(it2_ != end2_)) {
            is_end_ = true;
        }
    }

    ZipIterator& operator++() {
        ++it1_;
        ++it2_;
        if (!(it1_ != end1_) || !(it2_ != end2_)) {
            is_end_ = true;
        }
        return *this;
    }

    auto operator*() const {
        return std::pair{*it1_, *it2_};
    }

    bool operator!=(const ZipIterator& rhs) const {
        return is_end_ != rhs.is_end_ || (!is_end_ && (it1_ != rhs.it1_ || it2_ != rhs.it2_));
    }

private:
    It1 it1_, end1_;
    It2 it2_, end2_;
    bool is_end_;
};

auto Zip(const auto& a, const auto& b) {
    auto b1 = a.begin(), e1 = a.end();
    auto b2 = b.begin(), e2 = b.end();

    using It1 = decltype(b1);
    using It2 = decltype(b2);

    auto beg = ZipIterator<It1, It2>(b1, e1, b2, e2, false);
    auto fin = ZipIterator<It1, It2>(b1, e1, b2, e2, true);
    return Sequence{beg, fin};
}

template <class Iterator>
class GroupIterator {
public:
    GroupIterator(Iterator begin, Iterator end, bool is_end = false)
        : cur_{begin}, group_end_{begin}, end_{end}, is_end_{is_end} {
        if (!(cur_ != end_)) {
            is_end_ = true;
        } else {
            group_end_ = NextGroupEnd(cur_);
        }
    }

    GroupIterator& operator++() {
        if (is_end_) {
            return *this;
        }
        cur_ = group_end_;
        if (!(cur_ != end_)) {
            is_end_ = true;
        } else {
            group_end_ = NextGroupEnd(cur_);
        }
        return *this;
    }

    auto operator*() const {
        return Sequence{cur_, group_end_};
    }

    bool operator!=(const GroupIterator& rhs) const {
        return is_end_ != rhs.is_end_ || (!is_end_ && cur_ != rhs.cur_);
    }

private:
    Iterator NextGroupEnd(Iterator first) const {
        Iterator it = first;
        auto pivot = *first;
        ++it;
        while (it != end_ && (*it == pivot)) {
            ++it;
        }
        return it;
    }

    Iterator cur_, group_end_, end_;
    bool is_end_;
};

auto Group(const auto& sequence) {
    auto b = sequence.begin();
    auto e = sequence.end();
    using It = decltype(b);
    auto beg = GroupIterator<It>(b, e, false);
    auto fin = GroupIterator<It>(b, e, true);
    return Sequence{beg, fin};
}
