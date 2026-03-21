
#ifndef SLE_SOLVER_MODULE_MATRIXSOLVER_H
#define SLE_SOLVER_MODULE_MATRIXSOLVER_H

#include <vector>
#include <utility>
#include <initializer_list>

#include "MatrixTypes/DenseMatrix.h++"
#include "MatrixTypes/CSRMatrix.h++"
#include "Response.h++"
#include "solvers/tridiag_matrix_solver.h++"

// TO DO:
// Different kinds of solvers are used, implement infrastructure for direct and iterative methods

template<typename T, size_t n>
class IterativeSolver {
protected:
    std::vector<T> x;

    // sle params copied
    const CSR<T, n, n> A;
    const std::vector<T> b;
    std::vector<T> x_0;

    std::vector<double> err_history; // double to ensure error isn't rounded
    std::vector<double> time_history;
    bool enable_debug;

    int iterations;
    bool converged; // is converged in tolerance in given stop conditions

public:
    IterativeSolver() = delete;

    IterativeSolver(const CSR<T, n, n>& A, const std::vector<T>& b, const std::vector<T>& x_0, bool enable_debug = false) :
        A(A), b(b), x_0(x_0), enable_debug(enable_debug), x(x_0) {
        iterations = 0;
        converged = false;
    }

    [[nodiscard]]
    auto get_solution() {
        return x;
    }

    [[nodiscard]]
    auto get_err_history() {
        return err_history;
    }

    [[nodiscard]]
    auto get_time_history() {
        return time_history;
    }

    [[nodiscard]]
    auto get_iterations_count() {
        return iterations;
    }
};


template<typename T, class MType>
class MatrixSolver {
private:
    MType& A;
    std::vector<T>& b;

    Response<T> response;
public:
    MatrixSolver(MType& A, std::vector<T>& b): A(A), b(b) {};

    Response<T> solve(SolverMethod method) {
        if (method == SolverMethod::TridiagMatrix && A.isSquare() && A.dimensions().first > 2) {
            return solve_triag(A, b);
        }

        return {{0}, SolverStatus::Error};
    }

};




#endif //SLE_SOLVER_MODULE_MATRIXSOLVER_H
