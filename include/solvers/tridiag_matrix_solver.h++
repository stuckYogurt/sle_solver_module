//
// Created by  Владимир Малахов on 07.02.2026.
//

#ifndef SLE_SOLVER_MODULE_TRIDIAG_MATRIX_SOLVER_H
#define SLE_SOLVER_MODULE_TRIDIAG_MATRIX_SOLVER_H

#include "../MatrixSolver.h++"

template<typename T>
class Responce;

template<typename T, class MType>
Response<T> solve_triag(MType& A, std::vector<T>& d) {
    auto n = d.size();

    auto a = [&A](size_t i) { return A(i, i-1); };
    auto b = [&A](size_t i) { return A(i, i); };
    auto c = [&A](size_t i) { return A(i, i+1); };

    auto p = std::vector<T>(d.size());
    auto q = std::vector<T>(d.size());

    auto x = std::vector<T>(d.size());

    p[1] = - c(0) / b(0);
    q[1] = d[0] / b(0);
    for (size_t i = 1; i < n; i++) {
        p[i+1] = - c(i) / (a(i) * p[i] + b(i));
        q[i+1] = (d[i] - a(i) * q[i]) / (a(i) * p[i] + b(i));
    }

    x[n-1] = (d[n-1] - a(n-1) * q[n-1]) / (a(n-1) * p[n-1] + b(n-1));
    for (size_t i = n-1; i>0; i--) {
        x[i-1] = p[i] * x[i] + q[i];
    }

//    copy(p.begin(), p.end(), std::ostream_iterator<double>(std::cout, ", "));
//    copy(q.begin(), q.end(), std::ostream_iterator<double>(std::cout, ", "));

    return {x, SolverStatus::Success};
}


#endif //SLE_SOLVER_MODULE_TRIDIAG_MATRIX_SOLVER_H
