#pragma once

#include <map>
#include <utility>
#include <stdexcept>
#include <initializer_list>
#include <iterator>

template <typename KeyType, typename ValueType>
class RangeMap {
    using KeyRange = std::pair<KeyType, KeyType>;
    using Map = std::map<KeyRange, ValueType>;
    using Iterator = typename Map::iterator;
    using ConstIterator = typename Map::const_iterator;

public:
    RangeMap() = default;

    RangeMap(std::initializer_list<std::pair<KeyRange, ValueType>> init) {
        for (const auto& kv : init) {
            const auto& [rng, val] = kv;
            Insert(rng, val);
        }
    }

    void Insert(const KeyRange& key_range, const ValueType& value) {
        const auto [L, R] = key_range;
        if (!(L < R)) {
            throw std::invalid_argument("RangeMap::Insert: L>=R");
        }

        SplitAt(R);
        SplitAt(L);
        auto it = range_.lower_bound(KeyRange{L, KeyType{}});
        while (it != range_.end() && it->first.first < R) {
            it = range_.erase(it);
        }

        range_.insert(typename Map::value_type{KeyRange{L, R}, value});
    }

    void Remove(const KeyRange& key_range) {
        const auto [L, R] = key_range;
        if (!(L < R)) {
            throw std::invalid_argument("RangeMap::Remove: L>=R");
        }

        SplitAt(R);
        SplitAt(L);
        auto it = range_.lower_bound(KeyRange{L, KeyType{}});
        while (it != range_.end() && it->first.first < R) {
            it = range_.erase(it);
        }
    }

    void Clear() {
        range_.clear();
    }
    std::size_t Size() const {
        return range_.size();
    }
    bool Empty() const {
        return range_.empty();
    }

    bool Contains(const KeyType& x) const {
        return FindCovering(x) != range_.end();
    }

    const ValueType& Get(const KeyType& x) const {
        auto it = FindCovering(x);
        if (it == range_.end()) {
            throw std::out_of_range("RangeMap::Get: no value");
        }
        return it->second;
    }

private:
    Map range_;

    ConstIterator FindCovering(const KeyType& x) const {
        auto it = range_.lower_bound(KeyRange{x, KeyType{}});
        while (it != range_.end() && it->first.first == x) {
            ++it;
        }

        if (it == range_.begin()) {
            return range_.end();
        }

        auto cand = std::prev(it);
        const auto& [L, R] = cand->first;
        return (L <= x && x < R) ? cand : range_.end();
    }

    Iterator FindCovering(const KeyType& x) {
        auto it = range_.lower_bound(KeyRange{x, KeyType{}});
        while (it != range_.end() && it->first.first == x) {
            ++it;
        }

        if (it == range_.begin()) {
            return range_.end();
        }

        auto cand = std::prev(it);
        const auto& [L, R] = cand->first;
        return (L <= x && x < R) ? cand : range_.end();
    }

    Iterator SplitAt(const KeyType& t) {
        auto it = FindCovering(t);
        if (it == range_.end()) {
            return range_.end();
        }

        const auto [a, b] = it->first;
        if (!(a < t && t < b)) {
            return range_.end();
        }

        const ValueType v = it->second;
        range_.erase(it);
        range_.insert(typename Map::value_type{KeyRange{a, t}, v});
        return range_.insert(typename Map::value_type{KeyRange{t, b}, v}).first;
    }
};
