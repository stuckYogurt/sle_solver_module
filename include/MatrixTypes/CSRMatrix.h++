//
// Created by  Владимир Малахов on 28.02.2026.
//

#ifndef SLE_SOLVER_MODULE_CSRMATRIX_H
#define SLE_SOLVER_MODULE_CSRMATRIX_H

#include "Matrix.h++"
#include <vector>


template<typename T>
class CSR : public Matrix<T> {
private:
    size_t N; // number of non-zero values

    std::vector<T>& v;
    std::vector<T>& c;
    std::vector<T>& r;


public:
    CSR() = delete;

    // number of columns can't be deduced by vcr alone, n is provided
    CSR(std::vector<T>& v, std::vector<T>& c, std::vector<T>& r, size_t n) :
        Matrix<T>(std::pair(n, r.size())),
        v(this->m_[0]),
        c(this->m_[1]),
        r(this->m_[2])
    {
        this->v.emplace_back(v.begin(), v.end());
        this->c.emplace_back(c.begin(), c.end());
        this->r.emplace_back(r.begin(), r.end());

        N = v.size();
        this->m = r.size() - 1;

    }

    CSR(const Matrix<T>& matrix) : Matrix<T>(3, matrix.dimensions().second),
                             v(this->m_[0]),
                             c(this->m_[1]),
                             r(this->m_[2]),
                             N(0)
    {
        this->n = matrix.dimensions().first;
        r.reserve(this->n+1);
        for (size_t i = 0; i < this->n; i++) {
            r.emplace_back(N);

            for (size_t j = 0; j < this->m; j++) {
                if (matrix(i,j) != 0) {
                    v.emplace_back(matrix(i, j));
                    c.emplace_back(j);
                    N++;
                }
            }
        }
        r.emplace_back(N);
    }

    [[nodiscard]] std::pair<size_t, size_t> dimensions() const {
        return {this->n, this->m};
    }


    [[nodiscard]] T get_v(size_t i) {
        return v[i];
    }

    [[nodiscard]] T get_c(size_t i) {
        return c[i];
    }

    [[nodiscard]] T get_r(size_t i) {
        return r[i];
    }

    T operator()(size_t i, size_t j) const override {
        for (size_t k = r[i]; k < r[i+1]; k++) {
            if (c[k] == j) {
                return v[k];
            }
        }
        return 0;
    }




};

#endif //SLE_SOLVER_MODULE_CSRMATRIX_H
