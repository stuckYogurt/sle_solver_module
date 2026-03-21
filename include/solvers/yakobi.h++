
#ifndef SLE_SOLVER_MODULE_YAKOBI_ITERATION_H
#define SLE_SOLVER_MODULE_YAKOBI_ITERATION_H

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
class JacobiSolver : public IterativeSolver<T, n> {
private:
    std::vector<std::vector<T>> x_arr;
public:
    JacobiSolver(const CSR<T, n, n> &A, const std::vector<T> &b, const std::vector<T>& x_0, bool enable_debug = false) :
            IterativeSolver<T, n>(A, b, x_0, enable_debug) {
        x_arr.emplace_back(x_0);
    }

    void solve(double tol = 1e-6, int iter = 1000) {
        std::vector<double> x_new(n);

        auto diag = this->A.get_diagonal();

        for (T d: diag) {
            if (std::abs(d) < 1e-12) {
                throw std::runtime_error("Jacobi method: Zeros present on diagonal. Process suspended");
            }
        }

        const auto& v = this->A.get_v();
        const auto& c = this->A.get_c();
        const auto& r = this->A.get_r();

        for (int k = 0; k < iter; ++k) {
            auto iter_start_time = std::chrono::high_resolution_clock::now();
            for (int i = 0; i < n; ++i) {
                double sigma = 0.0;
                int start = r[i];
                int end = r[i + 1];

                // optimised csr item access
                for (int j = start; j < end; ++j) {
                    if (c[j] != i) {
                        sigma += v[j] * this->x[c[j]];
                    }
                }
                x_new[i] = (this->b[i] - sigma) / diag[i];
            }

            auto iter_end_time = std::chrono::high_resolution_clock::now();

            std::vector<double> Ax_new = this->A * x_new;
            double residual_norm = norm((this->A*x_new - this->b));

            if (this->enable_debug) {
                this->err_history.push_back(residual_norm);
                this->time_history.push_back((iter_end_time - iter_start_time).count() + *(this->time_history.end() - 1));
            }
            this->x = x_new;
            this->iterations ++;

            // --------
            x_arr.emplace_back(x_new);
            // --------

            if (residual_norm - 1e-10 <= tol) {
                this->converged = true;
                std::cout << "Jacobi done with residual " << residual_norm << " < " << tol << "\n";

                break;
            }
        }
    }

    T get_iters_before(double div = 1000) {
        double first_err = abs_norm(this->x_0 - this->b);
        auto target = first_err / div;

        int i = 1;
        for (; abs_norm(x_arr[i] - this->x) <= target; i++);

        return i;
    }
};




#endif //SLE_SOLVER_MODULE_YAKOBI_ITERATION_H
