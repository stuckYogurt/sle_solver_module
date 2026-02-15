//
// Created by  Владимир Малахов on 08.02.2026.
//

#ifndef SLE_SOLVER_MODULE_MATRIXSOLVER_H
#define SLE_SOLVER_MODULE_MATRIXSOLVER_H

#include <vector>
#include <utility>
#include <initializer_list>


enum class SolverStatus {
    Ready,
    Success,
    Error
};

enum class SolverMethod {
    TridiagMatrix,
};

template<typename T>
class Matrix {
private:
    size_t n;
    size_t m;
    std::vector<std::vector<T>> m_;
public:
    template<class K>

    Matrix() = delete;

    Matrix(const std::vector<std::vector<T>>& x) : m_(x) {}

    Matrix(std::initializer_list<std::initializer_list<int>> init) {
        for (const auto& row : init)
            m_.emplace_back(row.begin(), row.end());
        n = m_.size();
        if (n > 0)
            m = m_[0].size();
        else m = 0;
    }


    T operator()(size_t n, size_t m) const {
        return m_[n][m];
    }
};

template<typename T>
struct Response {
    std::vector<T> yield;
    SolverStatus newStatus;
};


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
        if (method == SolverMethod::TridiagMatrix) {
            return solve_triag(A, b);
        }

        return {{0}, SolverStatus::Error};
    }

};




#endif //SLE_SOLVER_MODULE_MATRIXSOLVER_H
