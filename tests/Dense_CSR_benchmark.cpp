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

    return A;
}

volatile double sink;
template<typename Matrix>
double benchmark(const Matrix& A, const vector<T>& x, int iters = 20)
{
    vector<T> y;

    auto start = high_resolution_clock::now();

    for(int i = 0; i < iters; i++) {
        y = A * x;
        sink += y[0];
    }

    auto end = high_resolution_clock::now();

    return duration<double>(end - start).count() / iters;
}


template<size_t N, size_t M>
void run_benchmark(ofstream& out,
                   double matrix_zero_ratio,
                   double vector_zero_ratio)
{
    cout << "Matrix " << N << "x" << M << endl;

    const auto dense = generate_dense<N,M>(matrix_zero_ratio);

    CSR<T, N, M> csr(dense);

    auto x = generate_vector(M, vector_zero_ratio);

    double dense_time = benchmark(dense, x);
    double csr_time   = benchmark(csr, x);

    cout << "Dense: " << dense_time << endl;
    cout << "CSR:   " << csr_time << endl;

    out << N << ","
        << matrix_zero_ratio << ","
        << vector_zero_ratio << ","
        << dense_time << ","
        << csr_time << "\n";
}


int main()
{
    ofstream out("results.csv");

    out << "size,matrix_zero_ratio,vector_zero_ratio,dense,csr\n";

    vector<double> matrix_zeros;
    for (size_t i = 0 ; i < 90; i++) {
        matrix_zeros.emplace_back((double)i/100);
    }

    auto vz = 0.7;

    for(auto mz : matrix_zeros)
        {
            run_benchmark<100,100>(out, mz, vz);
            run_benchmark<300,300>(out, mz, vz);
            run_benchmark<500,500>(out, mz, vz);
            run_benchmark<1000,1000>(out, mz, vz);
        }

    out.close();
}