// test_matrix_solver.cpp
#include <iostream>
#include <vector>
#include <iterator>
#include <cassert>
#include <cmath>
#include <iomanip>

// Include your matrix solver header here
#include <MatrixSolver.h++>


// Test utilities
namespace TestStuff {
    const double EPSILON = 1e-10;

    template<typename T>
    bool areEqual(const std::vector<T>& v1, const std::vector<T>& v2) {
        if (v1.size() != v2.size()) return false;
        for (size_t i = 0; i < v1.size(); ++i) {
            if (std::abs(v1[i] - v2[i]) > EPSILON) return false;
        }
        return true;
    }

    template<typename T>
    void printVector(const std::vector<T>& v, const std::string& name = "") {
        if (!name.empty()) std::cout << name << ": ";
        for (size_t i = 0; i < v.size(); ++i) {
            std::cout << v[i];
            if (i < v.size() - 1) std::cout << ", ";
        }
        std::cout << std::endl;
    }

    template<typename T>
    T getResidual(const Matrix<T>& A, const std::vector<T>& b, const std::vector<T>& x) {
        T maxRes = 0;
        size_t n = A.dimensions().first;
        for (size_t i = 0; i < n; ++i) {
            T calc_b = 0;
            for (size_t j = 0; j < n; ++j) {
                calc_b += A(i, j) * x[j];
            }
            T residual = std::abs(calc_b - b[i]);
            if (residual > maxRes) maxRes = residual;
        }
        return maxRes;
    }
}

// Test Fixture
class MatrixSolverTest {
private:
    int testsPassed = 0;
    int testsTotal = 0;

    void assertTrue(bool condition, const std::string& testName) {
        testsTotal++;
        if (condition) {
            std::cout << "P A S S: " << testName << std::endl;
            testsPassed++;
        } else {
            std::cout << "FAIL: " << testName << std::endl;
        }
    }

public:
    void runAll() {
        std::cout << "========================================" << std::endl;
        std::cout << "Running SLE Solver Unit Tests" << std::endl;
        std::cout << "========================================" << std::endl;
        std::cout << "Testing Tridiagonal Matrix Solving Method" << std::endl;

        _3x3();
        Diagonal();
        Ones();
        _4x4();
        Large();

        std::cout << std::endl << "========================================" << std::endl;
        std::cout << "Tests completed: " << testsPassed << "/ " << testsTotal << " passed" << std::endl;
        std::cout << "========================================" << std::endl;
    }

private:
    void _3x3() {
        std::cout << "\n--- Test 1: 3x3 ---" << std::endl;

        Matrix<double> A {{1, 7, 0},
                          {8, 2, 10},
                          {0, 9, 5}};
        std::vector<double> b {5, 7, 8};
        
        auto solve = MatrixSolver<double>(A, b);
        auto resp = solve.solve(SolverMethod::TridiagMatrix);

        TestStuff::printVector(resp.yield, "Solution");

        // Expected solution (calculated manually or from reference)
        std::vector<double> expected = {17. / 72, 49. / 72, 3. / 8};

        bool solutionCorrect = TestStuff::areEqual(resp.yield, expected);
        assertTrue(solutionCorrect, "Yield as expected for 3x3");

        // Check residual
        // Checked once
        double residual = TestStuff::getResidual(A, b, resp.yield);
        std::cout << "max residual " << residual << std::endl;
        assertTrue(residual < TestStuff::EPSILON, "Yield's residual is small");
    }

    void Diagonal() {
        std::cout << "\n--- Test 2: Diagonal Matrix ---" << std::endl;

        Matrix<double> A {{2, 0, 0},
                          {0, 3, 0},
                          {0, 0, 4}};
        std::vector<double> b {4, 9, 8};

        auto solve = MatrixSolver<double>(A, b);
        auto resp = solve.solve(SolverMethod::TridiagMatrix);

        TestStuff::printVector(resp.yield, "Solution");

        std::vector<double> expected = {2, 3, 2};

        assertTrue(TestStuff::areEqual(resp.yield, expected),
                   "Correct Solution");
    }

    void Ones() {
        std::cout << "\n--- Test 3: Matrix of ones ---" << std::endl;

        Matrix<double> A {{1, 0, 0},
                          {0, 1, 0},
                          {0, 0, 1}};
        std::vector<double> b {5, -3, 7};

        auto solve = MatrixSolver<double>(A, b);
        auto resp = solve.solve(SolverMethod::TridiagMatrix);

        assertTrue(TestStuff::areEqual(resp.yield, b),
                   "Correct Solution");
    }

    void _4x4() {
        std::cout << "\n--- Test 4: 4x4 ---" << std::endl;

        Matrix<double> A {{4, 1, 0, 0},
                          {1, 4, 1, 0},
                          {0, 1, 4, 1},
                          {0, 0, 1, 4}};
        std::vector<double> b {5, 6, 6, 5};

        auto solve = MatrixSolver<double>(A, b);
        auto resp = solve.solve(SolverMethod::TridiagMatrix);

        TestStuff::printVector(resp.yield, "Solution");

        // This system should have solution x = [1, 1, 1, 1]
        std::vector<double> expected(4, 1.0);
        assertTrue(TestStuff::areEqual(resp.yield, expected),
                   "Correct Solution");
    }

    void Large() {
        std::cout << "\n--- Test 5: 10x10 ---" << std::endl;

        const int n = 15;
        // 2 on diagonal, -1 on off-diagonals
        std::vector<std::vector<double>> data(n, std::vector<double>(n, 0));
        for (int i = 0; i < n; ++i) {
            data[i][i] = 2.0;
            if (i > 0) data[i][i-1] = -1.0;
            if (i < n-1) data[i][i+1] = -1.0;
        }

        Matrix<double> A(data);
        std::vector<double> b(n, 1.0);

        auto solve = MatrixSolver<double>(A, b);
        auto resp = solve.solve(SolverMethod::TridiagMatrix);

        TestStuff::printVector(resp.yield, "Solution");

        // x[i] = i*(n+1-i)/2
        bool isRight = true;
        for (int i = 0; i < n; ++i) {
            double expected = (i+1) * (n - i) / 2.0;
            if (std::abs(resp.yield[i] - expected) > TestStuff::EPSILON) {
                std::cout << "fail at " << i << " of x, got " << resp.yield[i] << ", expected " << expected << std::endl;
                isRight = false;
                break;
            }
        }
        assertTrue(isRight, "Correct Solution");
    }

};

// Main test runner
int main() {
    MatrixSolverTest test;
    test.runAll();

    return 0;
}