#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <fstream>
#include <iomanip>

#include "../include/MatrixTypes/DiagonalsMatrix.h++"
#include "../include/MatrixTypes/CSRMatrix.h++"
#include "../include/MatrixTypes/DenseMatrix.h++"

using namespace std;
using namespace std::chrono;

using T = double;

/* ============================
   Генерация вектора
   ============================ */
vector<T> generate_vector(size_t n, double zero_ratio)
{
    vector<T> v(n);

    mt19937 gen(42);
    uniform_real_distribution<T> val(-1.0, 1.0);
    uniform_real_distribution<double> prob(0.0, 1.0);

    for (size_t i = 0; i < n; i++)
        v[i] = (prob(gen) < zero_ratio) ? 0.0 : val(gen);

    return v;
}

/* ============================
   Генерация DenseMatrix
   ============================ */
template<size_t N, size_t M>
DenseMatrix<T, N, M> generate_dense(double zero_ratio)
{
    DenseMatrix<T, N, M> A;

    mt19937 gen(123);
    uniform_real_distribution<T> val(1., 15.0);
    uniform_real_distribution<double> prob(0.0, 1.0);

    for (size_t i = 0; i < N; i++)
        for (size_t j = 0; j < M; j++)
            A(i,j) = (prob(gen) > zero_ratio) ? 0.0 : val(gen);

    // Make diagonally dominant for better convergence
    for (size_t i = 0; i < N; i++) {
        T row_sum = 0;
        for (size_t j = 0; j < M; j++)
            if (i != j) row_sum += abs(A(i,j));
        A(i,i) = row_sum + val(gen);
    }

    return A;
}

/* ============================
   Бенчмарк итеративного метода
   ============================ */
template<typename Solver, typename... SolveArgs>
struct BenchmarkResult {
    double time_to_converge;
    int    iterations_to_converge;
    double final_error;
    bool   converged;
    vector<double> err_history;
    vector<double> time_history;
};

template<typename Solver, typename... SolveArgs>
BenchmarkResult<Solver, SolveArgs...> benchmark_iterative(
        const CSR<T, n, n>& A,
        const vector<T>& b,
        const vector<T>& x0,
        double tol,
        int max_iter,
        SolveArgs... extra_args)
{
    BenchmarkResult<Solver, SolveArgs...> result;

    auto start = high_resolution_clock::now();

    Solver solver(A, b, x0, false);

    if constexpr (sizeof...(SolveArgs) == 0) {
        solver.solve(tol, max_iter);
    } else {
        solver.solve(extra_args..., tol, max_iter);
    }

    auto end = high_resolution_clock::now();

    result.time_to_converge = duration<double>(end - start).count();
    result.iterations_to_converge = solver.get_iterations_count();
    result.converged = solver.get_converged();
    result.final_error = solver.get_final_error();
    result.err_history = solver.get_err_history();
    result.time_history = solver.get_time_history();

    return result;
}

/* ============================
   Запись истории сходимости
   ============================ */
template<typename HistoryVec>
void write_history(ofstream& out, const HistoryVec& history, const string& prefix)
{
    out << prefix;
    for (size_t i = 0; i < history.size(); i++) {
        out << history[i];
        if (i + 1 < history.size()) out << ",";
    }
    out << "\n";
}

/* ============================
   Запуск бенчмарка для метода
   ============================ */
template<size_t N, typename Solver, typename... SolveArgs>
void run_iterative_benchmark(
        ofstream& results_out,
        ofstream& history_out,
        const string& method_name,
        double matrix_zero_ratio,
        double vector_zero_ratio,
        SolveArgs... extra_args)
{
    cout << method_name << " | Matrix " << N << "x" << N << endl;

    const auto dense = generate_dense<N, N>(matrix_zero_ratio);
    CSR<T, N, N> csr(dense);

    auto x_exact = generate_vector<N>(N, vector_zero_ratio);
    auto b = csr * x_exact;
    auto x0 = generate_vector<N>(N, 0.9); // sparse initial guess

    const double tol = 1e-6;
    const int max_iter = 2000;

    auto result = benchmark_iterative<Solver, SolveArgs...>(
            csr, b, x0, tol, max_iter, extra_args...);

    cout << "  Converged: " << (result.converged ? "yes" : "no")
         << " | Iter: " << result.iterations_to_converge
         << " | Time: " << result.time_to_converge << "s"
         << " | Err: " << result.final_error << endl;

    // Результаты в CSV
    results_out << N << ","
                << matrix_zero_ratio << ","
                << vector_zero_ratio << ","
                << method_name << ","
                << result.converged << ","
                << result.iterations_to_converge << ","
                << result.time_to_converge << ","
                << result.final_error << "\n";

    // История сходимости (опционально, для детального анализа)
    if (!result.err_history.empty()) {
        history_out << N << ","
                    << matrix_zero_ratio << ","
                    << method_name << ",";
        write_history(history_out, result.err_history, "err:");
        history_out << N << ","
                    << matrix_zero_ratio << ","
                    << method_name << ",";
        write_history(history_out, result.time_history, "time:");
    }
}

/* ============================
   Main: запуск всех бенчмарков
   ============================ */
int main()
{
    // Файлы результатов для каждого метода
    ofstream out_jacobi("results_jacobi.csv");
    ofstream out_simple("results_simple_iteration.csv");
    ofstream out_seidel("results_gauss_seidel.csv");

    // Файлы истории сходимости
    ofstream hist_jacobi("history_jacobi.csv");
    ofstream hist_simple("history_simple_iteration.csv");
    ofstream hist_seidel("history_gauss_seidel.csv");

    // Заголовки
    auto write_header = [](ofstream& out) {
        out << "size,matrix_zero_ratio,vector_zero_ratio,method,converged,iterations,time_sec,final_error\n";
    };
    write_header(out_jacobi);
    write_header(out_simple);
    write_header(out_seidel);

    auto write_hist_header = [](ofstream& out) {
        out << "size,matrix_zero_ratio,method,data_type,values\n";
    };
    write_hist_header(hist_jacobi);
    write_hist_header(hist_simple);
    write_hist_header(hist_seidel);

    vector<double> matrix_zeros;
    for (size_t i = 0; i < 90; i++) {
        matrix_zeros.emplace_back(static_cast<double>(i) / 100);
    }

    const auto vector_zero_ratio = 0.7;
    const double tau = 0.1; // параметр для метода простой итерации

    for (auto mz : matrix_zeros) {
        // Якоби
        run_iterative_benchmark<100, JacobiSolver>(
                out_jacobi, hist_jacobi, "jacobi", mz, vector_zero_ratio);
        run_iterative_benchmark<300, JacobiSolver>(
                out_jacobi, hist_jacobi, "jacobi", mz, vector_zero_ratio);
        run_iterative_benchmark<500, JacobiSolver>(
                out_jacobi, hist_jacobi, "jacobi", mz, vector_zero_ratio);
        run_iterative_benchmark<1000, JacobiSolver>(
                out_jacobi, hist_jacobi, "jacobi", mz, vector_zero_ratio);

        // Простая итерация (с параметром tau)
        run_iterative_benchmark<100, SimpleIterationSolver>(
                out_simple, hist_simple, "simple_iter", mz, vector_zero_ratio, tau);
        run_iterative_benchmark<300, SimpleIterationSolver>(
                out_simple, hist_simple, "simple_iter", mz, vector_zero_ratio, tau);
        run_iterative_benchmark<500, SimpleIterationSolver>(
                out_simple, hist_simple, "simple_iter", mz, vector_zero_ratio, tau);
        run_iterative_benchmark<1000, SimpleIterationSolver>(
                out_simple, hist_simple, "simple_iter", mz, vector_zero_ratio, tau);

        // Гаусс-Зейдель
        run_iterative_benchmark<100, GaussSeidelSolver>(
                out_seidel, hist_seidel, "gauss_seidel", mz, vector_zero_ratio);
        run_iterative_benchmark<300, GaussSeidelSolver>(
                out_seidel, hist_seidel, "gauss_seidel", mz, vector_zero_ratio);
        run_iterative_benchmark<500, GaussSeidelSolver>(
                out_seidel, hist_seidel, "gauss_seidel", mz, vector_zero_ratio);
        run_iterative_benchmark<1000, GaussSeidelSolver>(
                out_seidel, hist_seidel, "gauss_seidel", mz, vector_zero_ratio);
    }

    // Закрытие файлов
    out_jacobi.close();   out_simple.close();   out_seidel.close();
    hist_jacobi.close();  hist_simple.close();  hist_seidel.close();

    cout << "Benchmark completed. Results saved to *_results.csv and *_history.csv files." << endl;

    return 0;
}