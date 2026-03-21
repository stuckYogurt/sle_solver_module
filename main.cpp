#include <iostream>
#include <MatrixSolver.h++>
#include <MatrixTypes/DenseMatrix.h++>
#include "include/MatrixTypes/CSRMatrix.h++"
#include "include/solvers/yakobi.h++"
#include "include/solvers/simple_iteration.h++"
#include "include/MatrixTypes/Vector.h++"

#include <fstream>
#include <iomanip>

template<typename T>
void print_vec(const std::vector<T>& vec) {
    for (auto q: vec) {
        std::cout << q << " ";
    }
    std::cout << std::endl;
}



using T = double;
int main() {
    DenseMatrix<T, 4,4> A = {{86,0,6,4},
                             {0,95,0,2},
                             {0,0,54,0},
                             {4,4,0,50}};
    CSR A_csr(A);
    std::vector<double> b = {1,1,1,1};
    std::vector<double> x_0 = {0, 0, 0, 0};

    JacobiSolver __solver(A_csr, b, x_0);
    __solver.solve(1e-12);
    auto x = __solver.get_solution();

    std::ofstream out("graphs.txt");
    out << "tau,iters\n";
    auto step = 0.001;
    for (double tau = 1e-5; tau < 0.021; tau += step) {
        SimpleIterationSolver solver(A_csr,b,x_0);

        solver.solve_by_sol(x, 1e-12, 1000, tau);
        out << tau << "," << solver.get_iterations_count() << "\n";
    }

    out.close();

    return 0;
}
