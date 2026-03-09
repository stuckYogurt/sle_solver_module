
#ifndef SLE_SOLVER_MODULE_DENSEMATRIX_H
#define SLE_SOLVER_MODULE_DENSEMATRIX_H

#include "array"
#include "vector"
#include <algorithm>
#include <iterator>
#include <iostream>

struct dims_t {
    size_t n;
    size_t m;
};

template<typename T, size_t n, size_t m>
class DenseMatrix {
private:
    std::array<T, n*m> arr;
public:
    DenseMatrix() {
        arr.fill(0);
    };

    DenseMatrix(std::array<T, n*m>& x) {
        std::copy(x.begin(), x.end(), arr.begin());
    }

    DenseMatrix(std::initializer_list<std::initializer_list<T>> init) {
        size_t i = 0;
        for (const auto& row : init) {
            std::copy(row.begin(), row.end(), arr.begin() + i * m);
            i++;
        }
    }

    // make eye matrix
    void EYE() {
        for (size_t i = 0; i < n; i++) {
            for (size_t j = 0; j < m; j++) {
                arr[m*i + j] = i == j ? 1 : 0;
            }
        }
    }

    [[nodiscard]] constexpr std::pair<size_t, size_t> dimensions() const {
        return {n, m};
    }

    [[nodiscard]] bool isSquare() const {
        return n == m && n > 0;
    }

    T& operator()(size_t i, size_t j) {
        return arr[i*m + j];
    }

    T operator()(size_t i, size_t j) const {
        return arr[i*m + j];
    }

    std::vector<T> operator*(const std::vector<T>& b) const {
        if (m != b.size()) {
            throw std::invalid_argument("Vectors must have the same size");
        }

        std::vector<T> result;
        result.reserve(n);

        T tmp;
        for (size_t i = 0; i < n; i++) {
            tmp = 0;
            for (size_t j = 0; j < m; j++) {
                tmp += operator()(i, j) * b[j];
            }

            result.emplace_back(tmp);
        }
        return result;
    }

    // placeholder for now, optimized solutions are to be implemented
    template<size_t k>
    DenseMatrix<T, n, k> operator*(const DenseMatrix<T, m, k>& rhs) const {
        DenseMatrix<T, n, k> product;

        for (size_t i = 0; i < n; i++) {
            for (size_t j = 0; j < k; j++) {
                T sum = 0;
                for (size_t p = 0; p < m; p++) {
                    sum += operator()(i, p) * rhs(p, j);
                }
                product(i, j) = sum;
            }
        }

        return product;
    }

    DenseMatrix<T, m, n> transpose() const {
        DenseMatrix<T, m, n> ret;

        for (size_t i = 0; i < n; i++) {
            for (size_t j = 0; j < m; j++) {
                ret(j,i) = operator()(i,j);
            }
        }
        return ret;
    }

    void print() const {
        for (size_t i = 0; i < n; i++) {
            for (size_t j = 0; j < m; j++) {
                std::cout << operator()(i,j) << " ";
            }
            std::cout << "\n";
        }
    }
};

#endif //SLE_SOLVER_MODULE_DENSEMATRIX_H
