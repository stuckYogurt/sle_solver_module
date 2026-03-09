#include "../include/MatrixTypes/DenseMatrix.h++"
#include "../include/MatrixTransform/QR.h++"
#include "../include/solvers/back_substitution.h++"
#include "../include/solvers/qr_solver.h++"

#include <gtest/gtest.h>
#include <array>

// Предполагается, что DenseMatrix и back_substitution уже объявлены

TEST(GaussBackSubstitution, _2x2)
{
    DenseMatrix<double, 2, 2> A{
            {1, 1},
            {0, 1}
    };

    auto x = back_substitution(A, {3., 2.});

    EXPECT_NEAR(x[0], 1.0, 1e-9);
    EXPECT_NEAR(x[1], 2.0, 1e-9);
}

TEST(GaussBackSubstitution, _3x3)
{
    DenseMatrix<double, 3, 3> A{
            {1, 1, 1},
            {0, 1, 1},
            {0, 0, 1}
    };

    auto x = back_substitution(A, {6,5,3});

    EXPECT_NEAR(x[0], 1.0, 1e-9);
    EXPECT_NEAR(x[1], 2.0, 1e-9);
    EXPECT_NEAR(x[2], 3.0, 1e-9);
}

TEST(GaussBackSubstitution, LargerSystem)
{
    DenseMatrix<double, 4, 4> A{
            {1, 2, 1, 5},
            {0, 1, 3, 1},
            {0, 0, 1, 9},
            {0, 0, 0, 1}
    };

    auto x = back_substitution(A, {9, 10, 7, 3});

    EXPECT_NEAR(x[0], -120., 1e-9);
    EXPECT_NEAR(x[1], 67., 1e-9);
    EXPECT_NEAR(x[2], -20., 1e-9);
    EXPECT_NEAR(x[3], 3., 1e-9);
}


// ---------------------
template<typename T>
bool vectors_approx_equal(const std::vector<T>& a, const std::vector<T>& b, T tol = 1e-6) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); ++i) {
        if (std::fabs(a[i] - b[i]) > tol) return false;
    }
    return true;
}

TEST(QRSolverTest, SquareMatrix) {
    DenseMatrix<double, 3, 3> A{
       {2.0, -1.0, 0.0},
       {-1.0, 2.0, -1.0},
       {0.0, -1.0, 2.0}
                                   };
    std::vector<double> b = {1.0, 0.0, 1.0};

    std::vector<double> x = qr_solver(A, b);

    std::vector<double> expected = {1.0, 1.0, 1.0};
    EXPECT_TRUE(vectors_approx_equal(x, expected));
}


// tall matrix (overdetermined) 4x3
TEST(QRSolverTest, TallMatrix) {
    DenseMatrix<double, 4, 3> A = {{
                                           {1.0, 1.0, 1.0},
                                           {2.0, 3.0, 4.0},
                                           {1.0, 0.0, 0.0},
                                           {0.0, 1.0, 0.0}
                                   }};
    std::vector<double> b = {6.0, 20.0, 1.0, 2.0};

    std::vector<double> x = qr_solver(A, b);

    // Check approximate solution Ax ~ b
    std::vector<double> Ax(4, 0.0);
    for (size_t i = 0; i < 4; ++i)
        for (size_t j = 0; j < 3; ++j)
            Ax[i] += A(i,j) * x[j];

    EXPECT_TRUE(vectors_approx_equal(Ax, b));
}

// wide matrix (underdetermined) 2x3
TEST(QRSolverTest, WideMatrix) {
    DenseMatrix<double, 2, 3> A = {{
                                           {1.0, 2.0, 3.0},
                                           {4.0, 5.0, 6.0}
                                   }};
    std::vector<double> b = {7.0, 8.0};

    std::vector<double> x = qr_solver(A, b);

    std::vector<double> Ax(2, 0.0);
    for (size_t i = 0; i < 2; ++i)
        for (size_t j = 0; j < 3; ++j)
            Ax[i] += A(i,j) * x[j];

    EXPECT_TRUE(vectors_approx_equal(Ax, b, 1e-5));
}

// Test zero matrix
TEST(QRSolverTest, ZeroMatrix) {
    DenseMatrix<double, 2, 2> A = {{
                                           {0.0, 0.0},
                                           {0.0, 0.0}
                                   }};
    std::vector<double> b = {0.0, 0.0};

    std::vector<double> x = qr_solver(A, b);

    std::vector<double> expected = {0.0, 0.0};
    EXPECT_TRUE(vectors_approx_equal(x, expected));
}

TEST(QRSolverTest, SingularMatrix) {
    DenseMatrix<double, 2, 2> A = {{
                                           {1.0, 2.0},
                                           {2.0, 4.0}
                                   }};
    std::vector<double> b = {3.0, 6.0};

    std::vector<double> x = qr_solver(A, b);

    // Check approximate solution Ax ≈ b
    std::vector<double> Ax(2, 0.0);
    for (size_t i = 0; i < 2; ++i)
        for (size_t j = 0; j < 2; ++j)
            Ax[i] += A(i,j) * x[j];

    EXPECT_TRUE(vectors_approx_equal(Ax, b, 1e-5));
}