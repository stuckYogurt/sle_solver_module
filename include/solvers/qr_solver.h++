
#ifndef SLE_SOLVER_MODULE_QR_SOLVER_H
#define SLE_SOLVER_MODULE_QR_SOLVER_H

#include "../MatrixTypes/DenseMatrix.h++"
#include "../MatrixTransform/QR.h++"
#include "../solvers/back_substitution.h++"

template<typename T, std::size_t n, std::size_t m>
std::vector<T> qr_solver(const DenseMatrix<T, n, m>& A, std::vector<T>& b) {
    QRHouseholder<T, n, m> A_decompose(A);

    auto rhs = A_decompose.getQ().transpose() * b;
    auto x = back_substitution(A_decompose.getR(), rhs);

    return x;
}

#endif //SLE_SOLVER_MODULE_QR_SOLVER_H
