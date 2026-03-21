
#ifndef SLE_SOLVER_MODULE_GAUSS_ZEIDEL_H
#define SLE_SOLVER_MODULE_GAUSS_ZEIDEL_H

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
class GaussSeidelSolver : public IterativeSolver<T, n> {
public:
    GaussSeidelSolver(const CSR<T, n, n> &A, const std::vector<T> &b, std::vector<T> x_0, bool enable_debug = false) :
            IterativeSolver<T, n>(A, b, x_0, enable_debug) {}

    void solve(double tol = 1e-6, int iter = 1000) {
        auto diag = this->A.get_diagonal();

        for (T d: diag) {
            if (std::abs(d) < 1e-12) {
                throw std::runtime_error("Gauss-Seidel method: Zeros present on diagonal. Process suspended");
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
                // optimization for in-place update
                this->x[i] = (this->b[i] - sigma) / diag[i];
            }

            auto iter_end_time = std::chrono::high_resolution_clock::now();

            double residual_norm = norm((this->A * this->x - this->b));

            if (this->enable_debug) {
                this->err_history.push_back(residual_norm);
                this->time_history.push_back((iter_end_time - iter_start_time).count() + *(this->time_history.end() - 1));
            }
            this->iterations ++;

            if (residual_norm < tol) {
                this->converged = true;
                std::cout << "Gauss-Seidel done with residual " << residual_norm << " < " << tol << "\n";

                break;
            }
        }
    }

};


#endif //SLE_SOLVER_MODULE_GAUSS_ZEIDEL_H
