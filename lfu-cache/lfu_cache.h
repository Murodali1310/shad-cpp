#pragma once

#include <unordered_map>
#include <list>
#include <stdexcept>
#include <utility>
#include <cstddef>
#include <limits>

template <typename Key, typename Value>
class LFUCache {
public:
    explicit LFUCache(std::size_t capacity) : capacity_(capacity), size_(0), min_freq_(0) {
    }

    LFUCache(const LFUCache&) = delete;
    LFUCache& operator=(const LFUCache&) = delete;

    void Set(const Key& key, const Value& value) {
        if (capacity_ == 0) {
            return;
        }

        auto it = items_.find(key);
        if (it != items_.end()) {
            it->second.value = value;
            Touch(key, it->second);
            return;
        }

        if (size_ == capacity_) {
            if (!HasNonEmptyList(min_freq_)) {
                RecomputeMinFreq();
            }
            auto it_list = freq_lists_.find(min_freq_);
            if (it_list == freq_lists_.end() || it_list->second.empty()) {
                min_freq_ = 0;
            } else {
                const Key evict_key = it_list->second.front();
                it_list->second.pop_front();
                items_.erase(evict_key);
                --size_;
                if (it_list->second.empty()) {
                    freq_lists_.erase(it_list);
                }
            }
        }

        min_freq_ = 1;
        auto& lst = freq_lists_[1];
        lst.push_back(key);
        items_[key] = Node{value, 1, std::prev(lst.end())};
        ++size_;
    }

    Value Get(const Key& key) {
        auto it = items_.find(key);
        if (it == items_.end()) {
            throw std::out_of_range("LFUCache::Get: key not found");
        }
        Value res = it->second.value;
        Touch(it->first, it->second);
        return res;
    }

    bool Erase(const Key& key) {
        auto it = items_.find(key);
        if (it == items_.end()) {
            return false;
        }

        const std::size_t old_freq = it->second.freq;

        auto it_list = freq_lists_.find(old_freq);
        if (it_list != freq_lists_.end()) {
            it_list->second.erase(it->second.it);
            if (it_list->second.empty()) {
                freq_lists_.erase(it_list);
            }
        }

        items_.erase(it);
        --size_;

        if (size_ == 0) {
            min_freq_ = 0;
        } else if (old_freq == min_freq_ && !HasNonEmptyList(min_freq_)) {
            RecomputeMinFreq();
        }

        return true;
    }

private:
    struct Node {
        Value value;
        std::size_t freq;
        typename std::list<Key>::iterator it;
    };

    void Touch(const Key& key, Node& node) {
        const std::size_t old_freq = node.freq;

        auto it_old = freq_lists_.find(old_freq);
        if (it_old != freq_lists_.end()) {
            it_old->second.erase(node.it);
            if (it_old->second.empty()) {
                freq_lists_.erase(it_old);
            }
        }

        if (old_freq == min_freq_ && !HasNonEmptyList(old_freq)) {
            min_freq_ = old_freq + 1;
        }

        const std::size_t new_freq = old_freq + 1;
        auto& new_list = freq_lists_[new_freq];
        new_list.push_back(key);
        node.freq = new_freq;
        node.it = std::prev(new_list.end());
    }

    bool HasNonEmptyList(std::size_t freq) const {
        auto it = freq_lists_.find(freq);
        return it != freq_lists_.end() && !it->second.empty();
    }

    void RecomputeMinFreq() {
        if (size_ == 0) {
            min_freq_ = 0;
            return;
        }
        std::size_t best = std::numeric_limits<std::size_t>::max();
        for (const auto& [f, lst] : freq_lists_) {
            if (!lst.empty() && f < best) {
                best = f;
            }
        }
        min_freq_ = (best == std::numeric_limits<std::size_t>::max()) ? 0 : best;
    }

    std::size_t capacity_;
    std::size_t size_;
    std::size_t min_freq_;
    std::unordered_map<Key, Node> items_;
    std::unordered_map<std::size_t, std::list<Key>> freq_lists_;
};
