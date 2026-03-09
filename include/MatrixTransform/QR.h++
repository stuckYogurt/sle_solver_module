
#ifndef SLE_SOLVER_MODULE_QR_H
#define SLE_SOLVER_MODULE_QR_H

#include <vector>
#include <cmath>
#include <stdexcept>
#include <iostream>

#include "../MatrixTypes/DenseMatrix.h++"
#include "../MatrixTypes/Vector.h++"

template<typename T, size_t n, size_t m>
class QRHouseholder {
private:
    DenseMatrix<T, n, n> Q;
    DenseMatrix<T, n, m> R;

    // yields normalized vector
    std::vector<T> householderVector(const std::vector<T>& x) {
        std::vector<T> v = x;

        T alpha = -std::copysign(norm(x), x[0]);

        v[0] -= alpha;

        T v_norm = norm(v);
        if (v_norm > 1e-12) {
            for (T& val : v) val /= v_norm;
        }

        return v;
    }

public:
    QRHouseholder(const DenseMatrix<T, n, m>& matrix) : R(matrix) {
        Q.EYE();

        size_t kmax = std::min(n - 1, m);
        for (size_t k = 0; k < kmax; k++) {
            std::vector<T> x(n - k);
            for (size_t i = k; i < n; i++) {
                x[i - k] = R(i, k);
            }

            std::vector<T> v = householderVector(x);

            // Apply to R: R_k+1 = H_k * R_k
            for (size_t j = k; j < m; j++) {
                T dot = 0;
                for (size_t i = 0; i < v.size(); i++) {
                    dot += v[i] * R(k + i, j);
                }
                dot *= 2.0;

                for (size_t i = 0; i < v.size(); i++) {
                    R(k + i, j) -= dot * v[i];
                }
            }

            // Q_k+1 = Q_k * H
            for (size_t i = 0; i < n; i++) {
                T dot = 0;
                for (size_t j = 0; j < v.size(); j++) {
                    dot += Q(i,k+j) * v[j];
                }
                dot *= 2.0;

                for (size_t j = 0; j < v.size(); j++) {
                    Q(i, k+j) -= dot * v[j];
                }
            }
        }
    }

    const auto& getQ() const {
        return Q;
    }
    const auto& getR() const {
        return R;
    }

    // Checking is left here to be used in place rather than in module testing only
    T isValid(const DenseMatrix<T, n, m>& A, double tolerance = 1e-10) const {
        auto product = Q * R;

        T maxDiff = 0;
        for (size_t i = 0; i < n; i++) {
            for (size_t j = 0; j < m; j++) {
                T diff = std::abs(product(i, j) - A(i, j));
                maxDiff = std::max(maxDiff, diff);
            }
        }

        return maxDiff;
    }
};


#endif //SLE_SOLVER_MODULE_QR_H
