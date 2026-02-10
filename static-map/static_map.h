#pragma once

#include <algorithm>
#include <vector>
#include <string>
#include <utility>
#include <ranges>

class StaticMap {
private:
    std::vector<std::pair<std::string, std::string>> items_ = {};

    struct Comparator {
        bool operator()(const std::pair<std::string, std::string>& item,
                        const std::string& key) const {
            return item.first < key;
        }
    };

public:
    explicit StaticMap(const std::vector<std::pair<std::string, std::string>>& items)
        : items_(items) {
        std::sort(items_.begin(), items_.end());
    }

    bool Find(const std::string& key, std::string* value) const {
        auto lower = std::lower_bound(items_.begin(), items_.end(), key, Comparator{});
        if (lower == items_.end()) {
            return false;
        }
        *value = lower->second;
        return key == lower->first;
    }
};
