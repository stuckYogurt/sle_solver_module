#include <iostream>
#include <MatrixSolver.h++>

template<typename T>
std::ostream operator<<(std::ostream os, std::vector<T> vec) {

}

int main() {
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


    // x[i] = i*(n+1-i)/2
//    bool isRight = true;
//    for (int i = 0; i < n; ++i) {
//        double expected = (i+1) * (n - i) / 2.0;
//        if (std::abs(resp.yield[i] - expected) > TestStuff::EPSILON) {
//            std::cout << "fail at " << i << " of x, got " << resp.yield[i] << ", expected " << expected << std::endl;
//            isRight = false;
//            break;
//        }
//    }

    copy(resp.yield.begin(), resp.yield.end(), std::ostream_iterator<double>(std::cout, ", "));
    return 0;
}
