#pragma once

#include <vector>
#include <memory>

class Spline {
public:
    Spline(std::vector<double> x, std::vector<double> y, double a = 0., double b = 0.);
    ~Spline();

    double Interpolate(double x) const;

private:
    class SplineImpl;
    std::unique_ptr<SplineImpl> impl_;
};
