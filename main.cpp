#include <iostream>
#include <MatrixSolver.h++>

template<typename T>
std::ostream operator<<(std::ostream os, std::vector<T> vec) {

}

int main() {
    Matrix<double> A {{1,7,0}, {8,2,10}, {0,9,5}};
    std::vector<double> b {5,7,8};
    std::cout<< A(1, 1) <<std::endl;

    auto solve = MatrixSolver<double>(A, b);

    auto resp = solve.solve(SolverMethod::TridiagMatrix);

    copy(resp.yield.begin(), resp.yield.end(), std::ostream_iterator<double>(std::cout, ", "));
    return 0;
}
