//
// Created by  Владимир Малахов on 28.02.2026.
//

#ifndef SLE_SOLVER_MODULE_MATRIX_H
#define SLE_SOLVER_MODULE_MATRIX_H

#include <vector>

template<typename T>
class Matrix {
protected:
    size_t n;
    size_t m;
    std::vector<std::vector<T>> m_;

public:
    template<class K>

    Matrix() = delete;

    // Empty matrix
    Matrix(std::pair<T,T> dims) : m_(dims.first) {
        for (auto& i : m_) {
            i->reserve(dims.second);
        }
    }

    Matrix(const std::vector<std::vector<T>>& x) : m_(x) {
        n = m_.size();
        if (n > 0)
            m = m_[0].size();
        else m = 0;
    }

    Matrix(std::initializer_list<std::initializer_list<int>> init) {
        for (const auto& row : init)
            m_.emplace_back(row.begin(), row.end());
        n = m_.size();
        if (n > 0)
            m = m_[0].size();
        else m = 0;
    }

    [[nodiscard]] std::pair<size_t, size_t> dimensions() const {
        return {n, m};
    }

    [[nodiscard]] bool isSquare() const {
        return n == m && n > 0;
    }

    virtual T operator()(size_t i, size_t j) const {
        return m_[i][j];
    }

    std::vector<T> operator*(std::vector<T>& b) {
        if (m != b.size()) {
            throw std::invalid_argument("Vectors must have the same size");
        }

        std::vector<T> result;
        result.reserve(m);

        T tmp;
        for (size_t i = 0; i < n; i++) {
            tmp = 0;
            for (size_t j = 0; j < m; j++) {
                tmp += operator()(i, j) * b[j];
            }

            result.emplace_back(tmp);
        }
    }
};

#endif //SLE_SOLVER_MODULE_MATRIX_H
