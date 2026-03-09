#include "../include/MatrixTypes/DenseMatrix.h++"
#include "../include/MatrixTransform/QR.h++"

#include <gtest/gtest.h>

TEST(QRDecomposition, SquareMatrix) {
    DenseMatrix<double, 5, 5> A({
        {2, 1, 0, 0, 0},
        {3, 1, 2, 0, 0},
        {0, 5, 2, 1, 0},
        {0, 0, 2, 1, 3},
        {0, 0, 0, 9, 8}});

    QRHouseholder<double, 5, 5> qr_A(A);
    EXPECT_LE(qr_A.isValid(A), 1e-10);
}

TEST(QRDecomposition, HighMatrix) {
    DenseMatrix<double, 5, 4> High({
       {2, 1, 0, 0},
       {3, 1, 2, 0},
       {0, 5, 2, 1},
       {0, 0, 2, 1},
       {0, 0, 0, 9}});

    QRHouseholder<double, 5, 4> qr_high(High);
    EXPECT_LE(qr_high.isValid(High), 1e-10);
}

TEST(QRDecomposition, BroadMatrix) {
    DenseMatrix<double, 4, 5> B({
        {2, 1, 0, 0, 0},
        {3, 1, 2, 0, 0},
        {0, 5, 2, 1, 0},
        {0, 0, 2, 1, 3}});

    QRHouseholder<double, 4, 5> qr_B(B);
    EXPECT_LE(qr_B.isValid(B), 1e-10);
}