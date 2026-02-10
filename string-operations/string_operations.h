#pragma once

#include <algorithm>
#include <cctype>
#include <charconv>
#include <cstring>
#include <fcntl.h>
#include <string>
#include <string_view>
#include <type_traits>
#include <unistd.h>
#include <vector>

inline bool StartsWith(std::string_view string, std::string_view text) {
    if (text.size() > string.size()) {
        return false;
    }
    return string.substr(0, text.size()) == text;
}

inline bool EndsWith(std::string_view string, std::string_view text) {
    if (text.size() > string.size()) {
        return false;
    }
    return string.substr(string.size() - text.size()) == text;
}

inline std::string_view StripPrefix(std::string_view string, std::string_view prefix) {
    if (StartsWith(string, prefix)) {
        return string.substr(prefix.size());
    }
    return string;
}

inline std::string_view StripSuffix(std::string_view string, std::string_view suffix) {
    if (EndsWith(string, suffix)) {
        return string.substr(0, string.size() - suffix.size());
    }
    return string;
}

inline std::string_view ClippedSubstr(std::string_view s, size_t pos,
                                      size_t n = std::string::npos) {
    if (pos >= s.size()) {
        return {};
    }
    return s.substr(pos, std::min(n, s.size() - pos));
}

inline std::string_view StripAsciiWhitespace(std::string_view s) {
    while (!s.empty() && std::isspace(static_cast<unsigned char>(s.front()))) {
        s.remove_prefix(1);
    }
    while (!s.empty() && std::isspace(static_cast<unsigned char>(s.back()))) {
        s.remove_suffix(1);
    }
    return s;
}

inline std::vector<std::string_view> StrSplit(std::string_view text, std::string_view delim) {
    std::vector<std::string_view> result;

    size_t count = 0;
    size_t pos = text.find(delim);
    while (pos != std::string_view::npos) {
        ++count;
        pos = text.find(delim, pos + delim.size());
    }
    result.reserve(count + 1);

    size_t start = 0;
    size_t end = text.find(delim);

    while (end != std::string_view::npos) {
        result.emplace_back(text.substr(start, end - start));
        start = end + delim.size();
        end = text.find(delim, start);
    }

    result.emplace_back(text.substr(start));
    return result;
}

inline std::string ReadN(const std::string& filename, size_t n) {
    int fd = open(filename.c_str(), O_RDONLY);
    if (fd == -1) {
        return {};
    }

    std::string buffer;
    buffer.resize(n);

    ssize_t bytes_read = read(fd, buffer.data(), n);
    close(fd);

    if (bytes_read < 0) {
        return {};
    }

    buffer.resize(bytes_read);
    return buffer;
}

inline std::string AddSlash(std::string_view path) {
    if (path.empty() || path.back() != '/') {
        std::string result;
        result.reserve(path.size() + 1);
        result.append(path);
        result.push_back('/');
        return result;
    }
    return std::string(path);
}

inline std::string_view RemoveSlash(std::string_view path) {
    if (path.size() > 1 && path.back() == '/') {
        return path.substr(0, path.size() - 1);
    }
    return path;
}

inline std::string_view Dirname(std::string_view path) {
    size_t pos = path.rfind('/');
    if (pos == std::string_view::npos) {
        return ".";
    }
    if (pos == 0) {
        return "/";
    }
    return path.substr(0, pos);
}

inline std::string_view Basename(std::string_view path) {
    size_t pos = path.rfind('/');
    if (pos == std::string_view::npos) {
        return path;
    }
    return path.substr(pos + 1);
}

inline std::string CollapseSlashes(std::string_view path) {
    std::string result;
    result.reserve(path.size());

    for (char c : path) {
        if (c == '/') {
            if (result.empty() || result.back() != '/') {
                result.push_back('/');
            }
        } else {
            result.push_back(c);
        }
    }
    return result;
}

inline std::string StrJoin(const std::vector<std::string_view>& strings,
                           std::string_view delimiter) {
    if (strings.empty()) {
        return {};
    }

    size_t total_size = 0;
    for (const auto& s : strings) {
        total_size += s.size();
    }
    if (!strings.empty()) {
        total_size += delimiter.size() * (strings.size() - 1);
    }

    std::string result;
    result.reserve(total_size);

    for (size_t i = 0; i < strings.size(); ++i) {
        if (i > 0) {
            result.append(delimiter);
        }
        result.append(strings[i]);
    }

    return result;
}

namespace impl {

template <typename T>
size_t GetSize(const T& t) {
    if constexpr (std::is_convertible_v<T, std::string_view>) {
        return std::string_view(t).size();
    } else if constexpr (std::is_integral_v<std::remove_reference_t<T>>) {
        char buf[64];
        auto res = std::to_chars(buf, buf + sizeof(buf), t);
        return res.ptr - buf;
    } else {
        return 0;
    }
}

template <typename T>
void Append(std::string& res, const T& t) {
    if constexpr (std::is_convertible_v<T, std::string_view>) {
        res.append(std::string_view(t));
    } else if constexpr (std::is_integral_v<std::remove_reference_t<T>>) {
        char buf[64];
        auto r = std::to_chars(buf, buf + sizeof(buf), t);
        res.append(buf, r.ptr - buf);
    }
}

}  // namespace impl

template <typename... Args>
std::string StrCat(Args&&... args) {
    size_t total_size = (impl::GetSize(args) + ... + 0);
    std::string result;
    result.reserve(total_size);
    (impl::Append(result, args), ...);
    return result;
}
