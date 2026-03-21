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



// ---------------------------------
// ---------------------------------
// ---------------------------------
// Iterative methods
// ---------------------------------

#include "../include/solvers/yakobi.h++"
#include "../include/solvers/simple_iteration.h++"
#include "../include/solvers/gauss-seidel.h++"
#include "../include/MatrixTypes/CSRMatrix.h++"

// Simple residual: ||A*x - b||
template<typename T, size_t n>
double compute_residual(const CSR<T, n, n>& A,
                        const std::vector<T>& x,
                        const std::vector<T>& b) {
    auto Ax = A * x;
    double err = 0;
    for (size_t i = 0; i < n; ++i)
        err += std::abs(Ax[i] - b[i]);
    return err;
}

TEST(JacobiSolver, ConvergesSimpleSystem) {
    using T = double;

    DenseMatrix<T, 4, 4> dense = {
            { 4, -1,  0,  0},
            {-1,  4, -1,  0},
            { 0, -1,  4, -1},
            { 0,  0, -1,  4}
    };
    CSR<T, 4,4> A(dense);

    std::vector<T> b(4, 1.0);
    std::vector<T> x0(4, 0.0);

    JacobiSolver<T, 4> solver(A, b, x0);
    solver.solve(1e-6, 1000);

    ASSERT_GT(solver.get_iterations_count(), 0);
    ASSERT_LE(solver.get_iterations_count(), 1000);

    auto x = solver.get_solution();
    double res = compute_residual<T, 4>(A, x, b);
    EXPECT_LT(res, 1e-4);
}

TEST(JacobiSolver, IdentityMatrix) {
    using T = double;

    DenseMatrix<T, 3, 3> dense;
    for (size_t i = 0; i < 3; ++i) dense(i,i) = 1;

    CSR<T, 3, 3> A(dense);
    std::vector<T> b = {2, 3, 4};
    std::vector<T> x0(3, 0);

    JacobiSolver<T, 3> solver(A, b, x0);
    solver.solve(1e-8, 100);

    auto x = solver.get_solution();
    for (size_t i = 0; i < 3; ++i)
        EXPECT_NEAR(x[i], b[i], 1e-6);
}

TEST(JacobiSolver, MaxIterationsLimit) {
    using T = double;

    DenseMatrix<T, 5, 5> dense = {
            { 4, -1,  0,  0,  0},
            {-1,  4, -1,  0,  0},
            { 0, -1,  4, -1,  0},
            { 0,  0, -1,  4, -1},
            { 0,  0,  0, -1,  4}
    };
    CSR<T, 5, 5> A(dense);


    JacobiSolver<T, 5> solver(A, std::vector<T>(5, 1), std::vector<T>(5, 0));
    solver.solve(1e-15, 10);

    EXPECT_EQ(solver.get_iterations_count(), 10);
    EXPECT_EQ(solver.get_solution().size(), 5);
}





TEST(SIterSolver, ConvergesSimpleSystem) {
    using T = double;

    DenseMatrix<T, 4, 4> dense = {
            { 4, -1,  0,  0},
            {-1,  4, -1,  0},
            { 0, -1,  4, -1},
            { 0,  0, -1,  4}
    };
    CSR<T, 4,4> A(dense);


    std::vector<T> b(4, 1.0);
    std::vector<T> x0(4, 0.0);

    SimpleIterationSolver<T, 4> solver(A, b, x0);
    solver.solve(1e-6, 1000, 0.1);

    ASSERT_GT(solver.get_iterations_count(), 0);
    ASSERT_LE(solver.get_iterations_count(), 1000);

    auto x = solver.get_solution();
    double res = compute_residual<T, 4>(A, x, b);
    EXPECT_LT(res, 1e-4);
}

TEST(SIterSolver, IdentityMatrix) {
    using T = double;

    DenseMatrix<T, 3, 3> dense;
    for (size_t i = 0; i < 3; ++i) dense(i,i) = 1;

    CSR<T, 3, 3> A(dense);
    std::vector<T> b = {2, 3, 4};
    std::vector<T> x0(3, 0);

    SimpleIterationSolver<T, 3> solver(A, b, x0);
    solver.solve(1e-8, 100, 0.1);

    auto x = solver.get_solution();
    for (size_t i = 0; i < 3; ++i)
        EXPECT_NEAR(x[i], b[i], 1e-6);
}

TEST(SIterSolver, MaxIterationsLimit) {
    using T = double;

    DenseMatrix<T, 5, 5> dense = {
            { 4, -1,  0,  0,  0},
            {-1,  4, -1,  0,  0},
            { 0, -1,  4, -1,  0},
            { 0,  0, -1,  4, -1},
            { 0,  0,  0, -1,  4}
    };
    CSR<T, 5, 5> A(dense);

    SimpleIterationSolver<T, 5> solver(A, std::vector<T>(5, 1), std::vector<T>(5, 0));
    solver.solve(1e-15, 10, 0.1);

    EXPECT_EQ(solver.get_iterations_count(), 10);
    EXPECT_EQ(solver.get_solution().size(), 5);
}




TEST(GaussZeidelSolver, ConvergesSimpleSystem) {
    using T = double;

    DenseMatrix<T, 4, 4> dense = {
            { 4, -1,  0,  0},
            {-1,  4, -1,  0},
            { 0, -1,  4, -1},
            { 0,  0, -1,  4}
    };
    CSR<T, 4,4> A(dense);

    std::vector<T> b(4, 1.0);
    std::vector<T> x0(4, 0.0);

    GaussSeidelSolver<T, 4> solver(A, b, x0);
    solver.solve(1e-6, 1000);

    ASSERT_GT(solver.get_iterations_count(), 0);
    ASSERT_LE(solver.get_iterations_count(), 1000);

    auto x = solver.get_solution();
    double res = compute_residual<T, 4>(A, x, b);
    EXPECT_LT(res, 1e-4);
}

TEST(GaussZeidelSolver, IdentityMatrix) {
    using T = double;

    DenseMatrix<T, 3, 3> dense;
    for (size_t i = 0; i < 3; ++i) dense(i,i) = 1;

    CSR<T, 3, 3> A(dense);
    std::vector<T> b = {2, 3, 4};
    std::vector<T> x0(3, 0);

    GaussSeidelSolver<T, 3> solver(A, b, x0);
    solver.solve(1e-8, 100);

    auto x = solver.get_solution();
    for (size_t i = 0; i < 3; ++i)
        EXPECT_NEAR(x[i], b[i], 1e-6);
}

TEST(GaussZeidelSolver, MaxIterationsLimit) {
    using T = double;

    DenseMatrix<T, 5, 5> dense = {
            { 4, -1,  0,  0,  0},
            {-1,  4, -1,  0,  0},
            { 0, -1,  4, -1,  0},
            { 0,  0, -1,  4, -1},
            { 0,  0,  0, -1,  4}
    };
    CSR<T, 5, 5> A(dense);


    GaussSeidelSolver<T, 5> solver(A, std::vector<T>(5, 1), std::vector<T>(5, 0));
    solver.solve(1e-15, 10);

    EXPECT_EQ(solver.get_iterations_count(), 10);
    EXPECT_EQ(solver.get_solution().size(), 5);
}

