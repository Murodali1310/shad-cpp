#pragma once

#include <stdexcept>
#include <cmath>
enum class RootCount { kZero, kOne, kTwo, kInf };

struct Roots {
    RootCount count;
    double first;
    double second;
};

Roots SolveQuadratic(int a, int b, int c) {
    Roots r{};

    if (a == 0) {
        if (b == 0) {
            r.count = (c == 0) ? RootCount::kInf : RootCount::kZero;
            return r;
        }
        r.count = RootCount::kOne;
        r.first = -static_cast<double>(c) / static_cast<double>(b);
        return r;
    }

    int64_t aa = a;
    int64_t bb = b;
    int64_t cc = c;
    int64_t d_int = bb * bb - 4LL * aa * cc;

    if (d_int < 0) {
        r.count = RootCount::kZero;
        return r;
    }
    if (d_int == 0) {
        r.count = RootCount::kOne;
        r.first = -static_cast<double>(bb) / (2.0 * static_cast<double>(aa));
        return r;
    }

    long double d = static_cast<long double>(d_int);
    long double sqrt_d = std::sqrt(d);
    double x1 = static_cast<double>((-bb - sqrt_d) / (2.0L * aa));
    double x2 = static_cast<double>((-bb + sqrt_d) / (2.0L * aa));

    if (x1 < x2) {
        r.first = x1;
        r.second = x2;
    } else {
        r.first = x2;
        r.second = x1;
    }
    r.count = RootCount::kTwo;
    return r;
}
