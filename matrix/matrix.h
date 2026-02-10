#pragma once

#include <vector>

class Matrix {
private:
    std::vector<std::vector<double>> matrix_;
    std::size_t rows_ = 0;
    std::size_t columns_ = 0;

public:
    Matrix() = default;

    Matrix(std::size_t rows, std::size_t columns) : rows_(rows), columns_(columns) {
        matrix_.resize(rows_);
        for (auto& vec : matrix_) {
            vec.resize(columns_);
        }
    }
    Matrix(std::size_t rows) : Matrix(rows, rows) {
    }
    Matrix(const std::vector<std::vector<double>>& m)
        : matrix_(m), rows_(m.size()), columns_(m.empty() ? 0 : m[0].size()) {
    }

    size_t Rows() const {
        return rows_;
    }

    size_t Columns() const {
        return columns_;
    }

    double& operator[](size_t idx, size_t jdx) {
        return matrix_[idx][jdx];
    }

    const double& operator[](size_t idx, size_t jdx) const {
        return matrix_[idx][jdx];
    }
};

Matrix& operator+=(Matrix& a, const Matrix& b) {
    for (size_t i = 0; i < a.Rows(); ++i) {
        for (size_t j = 0; j < a.Columns(); ++j) {
            a[i, j] += b[i, j];
        }
    }
    return a;
}

Matrix operator+(Matrix lhs, const Matrix& rhs) {
    lhs += rhs;
    return lhs;
}

Matrix& operator-=(Matrix& a, const Matrix& b) {
    for (size_t i = 0; i < a.Rows(); ++i) {
        for (size_t j = 0; j < a.Columns(); ++j) {
            a[i, j] -= b[i, j];
        }
    }
    return a;
}

Matrix operator-(Matrix lhs, const Matrix& rhs) {
    lhs -= rhs;
    return lhs;
}

Matrix operator*(const Matrix& mtr1, const Matrix& mtr2) {
    Matrix res(mtr1.Rows(), mtr2.Columns());
    for (size_t i = 0; i < mtr1.Rows(); ++i) {
        for (size_t j = 0; j < mtr2.Columns(); ++j) {
            for (size_t t = 0; t < mtr1.Columns(); ++t) {
                res[i, j] += mtr1[i, t] * mtr2[t, j];
            }
        }
    }
    return res;
}

Matrix& operator*=(Matrix& mtr1, const Matrix& mtr2) {
    mtr1 = mtr1 * mtr2;
    return mtr1;
}

Matrix Identity(size_t n) {
    Matrix res(n);
    for (size_t i = 0; i < static_cast<size_t>(n); ++i) {
        res[i, i] = 1.0;
    }
    return res;
}

Matrix Transpose(const Matrix& mtr) {
    Matrix res(mtr.Columns(), mtr.Rows());
    for (size_t i = 0; i < mtr.Rows(); ++i) {
        for (size_t j = 0; j < mtr.Columns(); ++j) {
            res[j, i] = mtr[i, j];
        }
    }
    return res;
}
