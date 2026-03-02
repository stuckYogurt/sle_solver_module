#include "../include/MatrixTypes/Matrix.h++"
#include "../include/MatrixTypes/DenseMatrix.h++"
#include "../include/MatrixTypes/Vector.h++"
#include "../include/MatrixTypes/CSRMatrix.h++"

#include <gtest/gtest.h>

TEST(MatrixTypes, IsDefinitionCorrect) {
    Matrix<double> A({
        {2, 1, 0, 0, 0},
        {3, 1, 2, 0, 0},
        {0, 5, 2, 1, 0},
        {0, 0, 2, 1, 3},
        {0, 0, 0, 9, 8}});

    DenseMatrix<double> A_dense(A, 3);

    for (size_t i = 0; i < A.dimensions().first; i++) {
        for (size_t j = 0; j < A.dimensions().second; j++) {
            EXPECT_EQ(A(i,j), A_dense(i,j)) << "Definition of DenseMatrix is incorrect at (" << i << ", " << j << ")\n";
        }
    }

    CSR<double> A_csr(A);

    for (size_t i = 0; i < A.dimensions().first; i++) {
        for (size_t j = 0; j < A.dimensions().second; j++) {
            EXPECT_EQ(A(i,j), A_csr(i,j)) << "Definition of CSR matrix is incorrect at (" << i << ", " << j << ")\n";
        }
    }
}

TEST(MatrixAlgebra, Vectors) {
    std::vector<double> a = {1, 4, 5, 3};
    std::vector<double> b = {7, 10, 2, 0};
    std::vector<double> sum = {1+7, 4+10, 5+2, 3};

    EXPECT_EQ(a + b, sum) << "Sum of vecs is incorrect";

    double k = 25;
    for (size_t i = 0; i < 4; i++) {
        EXPECT_EQ(a[i] * k, (a*k)[i]) << "Product of vec and scalar is incorrect at (" << i << ")\n";
    }

    EXPECT_EQ(57, a*b) << "Scalar product of vecs is incorrect";

    Matrix<double> EYE = {
            {1, 0, 0, 0},
            {0, 1, 0, 0},
            {0, 0, 1, 0},
            {0, 0, 0, 1}
    };

    EXPECT_EQ(a, EYE*a);
    EXPECT_EQ(b, EYE*b);

    Matrix<double> A({
        {2, 1, 0, 0},
        {3, 1, 2, 0},
        {0, 5, 2, 1},
        {0, 0, 2, 1},});

    std::vector<double> A_sol = {6,17,33,13};
    EXPECT_EQ(A_sol, A*a);

}