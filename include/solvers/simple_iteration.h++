
#ifndef SLE_SOLVER_MODULE_SIMPLE_ITERATION_H
#define SLE_SOLVER_MODULE_SIMPLE_ITERATION_H

#include <iostream>
#include <vector>
#include <cmath>
#include <chrono>
#include <iomanip>
#include <numeric>
#include <stdexcept>

#include "../MatrixSolver.h++"
#include "../MatrixTypes/CSRMatrix.h++"
#include "../MatrixTypes/Vector.h++"


template<typename T, size_t n>
class SimpleIterationSolver : public IterativeSolver<T, n> {
private:
    double last_res = 0;
public:
    SimpleIterationSolver(const CSR<T, n, n> &A, const std::vector<T> &b, const std::vector<T>& x_0, bool enable_debug = false) :
            IterativeSolver<T, n>(A, b, x_0, enable_debug) {}

    void solve(double tol = 1e-6, int iter = 1000, double tau = 1.0) {
        const auto& v = this->A.get_v();
        const auto& c = this->A.get_c();
        const auto& r = this->A.get_r();

        for (int k = 0; k < iter; ++k) {
            auto iter_start_time = std::chrono::high_resolution_clock::now();

            auto x_new = this->x + tau * (this->b - this->A * this->x);

            auto iter_end_time = std::chrono::high_resolution_clock::now();

            std::vector<double> Ax_new = this->A * x_new;
            double residual_norm = norm((this->A * x_new - this->b));

            if (this->enable_debug) {
                this->err_history.push_back(residual_norm);
                this->time_history.push_back((iter_end_time - iter_start_time).count() + *(this->time_history.end() - 1));
            }

            this->x = x_new;
            this->iterations ++;
            this->last_res = residual_norm;

            if (residual_norm < tol) {
                this->converged = true;
                std::cout << "Simple iteration done with residual " << residual_norm << " < " << tol << "\n";
                break;
            }
        }

        std::cout << "Didn't succeed specified residual " << this->last_res << " > " << tol << "\n";
    }

    void solve_by_sol(const std::vector<T>& sol, double tol = 1e-12, int iter = 1000, double tau = 1.0) {
        const auto& v = this->A.get_v();
        const auto& c = this->A.get_c();
        const auto& r = this->A.get_r();

        for (int k = 0; k < iter; ++k) {
            auto iter_start_time = std::chrono::high_resolution_clock::now();

            auto x_new = this->x + tau * (this->b - this->A * this->x);

            auto iter_end_time = std::chrono::high_resolution_clock::now();

//            std::vector<double> Ax_new = this->A * x_new;
//            double residual_norm = norm((this->A * x_new - this->b));

//            if (this->enable_debug) {
//                this->err_history.push_back(residual_norm);
//                this->time_history.push_back((iter_end_time - iter_start_time).count() + *(this->time_history.end() - 1));
//            }

            this->x = x_new;
            this->iterations ++;
//            this->last_res = residual_norm;

            if (norm(x_new - sol) < tol) {
                this->converged = true;
                std::cout << "Simple iteration done with residual " << " < " << tol << "\n";
                break;
            }
        }

        std::cout << "Didn't succeed specified residual " << this->last_res << " > " << tol << "\n";
    }

};


#endif //SLE_SOLVER_MODULE_SIMPLE_ITERATION_H
