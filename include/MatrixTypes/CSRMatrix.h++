//
// Created by  Владимир Малахов on 28.02.2026.
//

#ifndef SLE_SOLVER_MODULE_CSRMATRIX_H
#define SLE_SOLVER_MODULE_CSRMATRIX_H

#include "Matrix.h++"


template<typename T>
class CSR : public Matrix<T> {
private:
    size_t N; // number of non-zero values

    std::vector<T>& v;
    std::vector<T>& c;
    std::vector<T>& r;


public:
    CSR() : Matrix<T>(std::pair(3, 0)),
            v(this->m_[0]),
            c(this->m_[0]),
            r(this->m_[0]) {}

    // number of columns can't be deduced by vcr alone, n is provided
    CSR(std::vector<T>& v, std::vector<T>& c, std::vector<T>& r, size_t n) : CSR(), Matrix<T>::n(n) {
        this->v.emplace_back(v.begin(), v.end());
        this->c.emplace_back(c.begin(), c.end());
        this->r.emplace_back(r.begin(), r.end());

        N = v.size();
        this->m = r.size() - 1;

    }

    CSR(Matrix<T>& matrix) : CSR(), Matrix<T>::n(matrix.dimensions().first), Matrix<T>::m(matrix.dimensions().second), N(0) {
        r.reserve(this->m+1);
        for (size_t i = 0; i < this->n; i++) {
            for (size_t j = 0; j < this->m; j++) {
                if (matrix[i][j] != 0) {
                    if (r.size() < i) {
                        r.emplace_back(N);
                    }

                    v.emplace_back(matrix[i][j]);
                    c.epmlace_back(j);
                    N++;
                }
            }
        }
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


    [[nodiscard]] bool isSquare() const = delete;

    T operator()(size_t i, size_t j) const override {
        for (size_t k = r(i); k < r(i+1); k++) {
            if (c(k) == j) {
                return v(k);
            }
        }
        return 0;
    }




};

#endif //SLE_SOLVER_MODULE_CSRMATRIX_H
