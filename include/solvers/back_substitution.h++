
#ifndef SLE_SOLVER_MODULE_BACK_SUBSTITUTION_H
#define SLE_SOLVER_MODULE_BACK_SUBSTITUTION_H

#include "../MatrixTypes/DenseMatrix.h++"

template<typename T, std::size_t n, std::size_t m>
std::vector<T> back_substitution(const DenseMatrix<T, n, m>& A, std::vector<T> b)
{
    std::vector<T> x;
    x.resize(m);

    for (int i = (int)m - 1; i >= 0; i--) {
        T sum = b[i];

        for (size_t j = (size_t)i + 1; j < m; j++) {
            sum -= A(i, j) * x[j];
        }

        x[i] = sum / A(i, i);
    }

//    std::cout << "answer:\n";
//    for (auto i: x) {
//        std::cout << i << " ";
//    }
//    std::cout << '\n';
    return x;
}

#endif //SLE_SOLVER_MODULE_BACK_SUBSTITUTION_H
