//
// Created by  Владимир Малахов on 08.02.2026.
//

#ifndef SLE_SOLVER_MODULE_MATRIXSOLVER_H
#define SLE_SOLVER_MODULE_MATRIXSOLVER_H

#include <vector>
#include <utility>
#include <initializer_list>

#include <MatrixTypes/Matrix.h++>
#include <Response.h++>
#include <tridiag_matrix_solver.h++>

template<typename T>
class MatrixSolver {
private:
    Matrix<T>& A;
    std::vector<T>& b;

    std::vector<T> answer;
public:
    MatrixSolver(Matrix<T>& A, std::vector<T>& b): A(A), b(b) {};

    Response<T> solve(SolverMethod method) {
        if (method == SolverMethod::TridiagMatrix && A.isSquare() && A.dimensions().first > 2) {
            return solve_triag(A, b);
        }

        return {{0}, SolverStatus::Error};
    }

};




#endif //SLE_SOLVER_MODULE_MATRIXSOLVER_H
