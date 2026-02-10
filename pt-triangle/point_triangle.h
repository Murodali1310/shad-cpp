#pragma once

#include <cstdint>
#include <stdexcept>

struct Point {
    int64_t x, y;
};

struct Triangle {
    Point a, b, c;
};

Point VecTwoPoint(const Point& pt1, const Point& pt2) {
    return {pt2.x - pt1.x, pt2.y - pt1.y};
}

int64_t CrossPoint(const Point& vec1, const Point& vec2) {
    return vec1.x * vec2.y - vec2.x * vec1.y;
}
bool IsPointInTriangle(const Triangle& t, const Point& pt) {
    Point vec_ab;
    Point vec_bc;
    Point vec_ca;
    vec_ab = VecTwoPoint(t.a, t.b);
    vec_bc = VecTwoPoint(t.b, t.c);
    vec_ca = VecTwoPoint(t.c, t.a);
    Point vec_ap;
    Point vec_bp;
    Point vec_cp;
    vec_ap = VecTwoPoint(t.a, pt);
    vec_bp = VecTwoPoint(t.b, pt);
    vec_cp = VecTwoPoint(t.c, pt);

    if ((CrossPoint(vec_ab, vec_ap) >= 0 && CrossPoint(vec_bc, vec_bp) >= 0 &&
         CrossPoint(vec_ca, vec_cp) >= 0) ||
        (CrossPoint(vec_ab, vec_ap) <= 0 && CrossPoint(vec_bc, vec_bp) <= 0 &&
         CrossPoint(vec_ca, vec_cp) <= 0)) {
        return true;
    }
    return false;
}
