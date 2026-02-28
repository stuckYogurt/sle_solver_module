//
// Created by  Владимир Малахов on 28.02.2026.
//

#ifndef SLE_SOLVER_MODULE_DENSEMATRIX_H
#define SLE_SOLVER_MODULE_DENSEMATRIX_H

#include "Matrix.h++"

// Square matrix stored by non-zero diagonals
template<typename T>
class DenseMatrix : public Matrix<T> {
private:
    size_t diag_count;
public:
    // Count of diagonals must be uneven for defined behaviour
    DenseMatrix(Matrix<T> matrix, size_t diag_count):
        diag_count(diag_count),
        Matrix<T>::n(matrix.dimensions().first),
        Matrix<T>::m(matrix.dimensions().second)
    {
        for (int diag = -diag_count/2; diag < (int)diag_count/2 + 1; diag++) {
            this->m_.emplace_back(diag_count - abs(diag));

            for (size_t i = 0; i < diag_count - abs(diag); i++) {
                this->m_[this->m_.size()].emplace_back(matrix(i - diag, i));
            }
        }
    }

    T operator()(size_t i, size_t j) const override {

        return this->m_[j-i][j];
    }


};

#endif //SLE_SOLVER_MODULE_DENSEMATRIX_H
