
#ifndef SLE_SOLVER_MODULE_CSRMATRIX_H
#define SLE_SOLVER_MODULE_CSRMATRIX_H

#include "DenseMatrix.h++"
#include <vector>
#include <algorithm>


template<typename T, size_t n, size_t m>
class CSR {
private:
    size_t N; // number of non-zero values

    std::vector<T> v;
    std::vector<size_t> c;
    std::vector<size_t> r;

public:
    CSR() = delete;

    CSR(std::vector<T>& v, std::vector<size_t>& c, std::vector<size_t>& r) : v(v), c(c), r(r), N(v.size()) {}

    explicit CSR(const DenseMatrix<T, n, m>& matrix) : N(0)
    {
        r.resize(n+1);
        for (size_t i = 0; i < n; i++) {
            r[i] = N;

            for (size_t j = 0; j < m; j++) {
                if (matrix(i,j) != 0) {
                    v.emplace_back(matrix(i, j));
                    c.emplace_back(j);
                    N++;
                }
            }
        }
        r[n] = N;
    }

    [[nodiscard]] dims_t dimensions() const {
        return {n, m};
    }


    [[nodiscard]] T get_v(size_t i) const {
        return v[i];
    }

    [[nodiscard]] size_t get_c(size_t i) const {
        return c[i];
    }

    [[nodiscard]] size_t get_r(size_t i) const {
        return r[i];
    }

    T operator()(size_t i, size_t j) const {
        for (size_t k = r[i]; k < r[i+1]; k++) {
            if (c[k] == j) {
                return v[k];
            }
        }
        return 0;
    }

    std::vector<T> operator*(const std::vector<T>& b) const {
        std::vector<T> result(n, 0);

        for (size_t i = 0; i < n; i++) {
            T sum = 0;
            for (size_t j = r[i]; j < r[i + 1]; j++) {
                sum += v[j] * b[c[j]];
            }
            result[i] = sum;
        }

        return result;
    }


};

#endif //SLE_SOLVER_MODULE_CSRMATRIX_H
