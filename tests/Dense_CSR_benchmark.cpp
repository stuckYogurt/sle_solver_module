#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <fstream>
#include <iomanip>

#include "../include/MatrixTypes/DenseMatrix.h++"
#include "../include/MatrixTypes/CSRMatrix.h++"
#include "../include/MatrixTypes/Matrix.h++"

using namespace std;
using namespace std::chrono;

using T = double;

/* ==========================================
   Генератор обычной матрицы с k диагоналями
   ========================================== */
Matrix<T> generate_matrix_with_diagonals(size_t n,
                                         size_t diag_count)
{
    Matrix<T> A(n, n);
    A.zero();

    std::mt19937 gen(42);
    std::uniform_real_distribution<T> dist(-1.0, 1.0);


    int half = static_cast<int>(diag_count) / 2;

    for (int d = -half; d <= half; ++d) {

        size_t len;

        if (d >= 0)
            len = std::min(n, n - d);
        else
            len = std::min(n + d, n);

        for (size_t k = 0; k < len; ++k) {
            size_t i = (d >= 0) ? k : k - d;
            size_t j = (d >= 0) ? k + d : k;

            A.change(i, j, dist(gen));
        }
    }

    return A;
}

/* ==========================================
   Генерация вектора
   ========================================== */
vector<T> generate_vector(size_t n, double zero_ratio)
{
    vector<T> v(n);

    std::mt19937 gen(1337);
    std::uniform_real_distribution<T> dist(-1.0, 1.0);
    std::uniform_real_distribution<double> prob(0.0, 1.0);

    for (size_t i = 0; i < n; ++i)
        v[i] = (prob(gen) < zero_ratio) ? 0.0 : dist(gen);

    return v;
}

/* ==========================================
   Бенчмарк умножения
   ========================================== */
template<typename MatrixType>
double benchmark(const MatrixType& A,
                 const vector<T>& x,
                 size_t iterations = 20)
{
    vector<T> result;

    // прогрев
    result = A * x;

    auto start = high_resolution_clock::now();

    for (size_t i = 0; i < iterations; ++i)
        result = A * x;

    auto end = high_resolution_clock::now();

    duration<double> elapsed = end - start;
    return elapsed.count() / iterations;
}

/* ==========================================
   Проверка корректности
   ========================================== */
bool check_equal(const vector<T>& a,
                 const vector<T>& b,
                 double eps = 1e-9)
{
    if (a.size() != b.size()) return false;

    for (size_t i = 0; i < a.size(); ++i)
        if (abs(a[i] - b[i]) > eps)
            return false;

    return true;
}

/* ==========================================
   Основной тест
   ========================================== */
int main()
{
    vector<size_t> sizes = {500, 1000, 2000, 4000};
    vector<size_t> diagonals = {3, 5, 15, 51};
    vector<double> vector_zero_ratios = {0.0, 0.9};

    ofstream out("results.csv");
    out << "size,diagonals,vector_zero_ratio,"
        << "dense_time,csr_time\n";

    cout << fixed << setprecision(6);

    for (auto n : sizes)
    {
        cout << "\nРазмер: " << n << "x" << n << endl;

        for (auto k : diagonals)
        {
            if (k > n) continue;

            cout << "  Диагоналей: " << k << endl;

            Matrix<T> base = generate_matrix_with_diagonals(n, k);

            DenseMatrix<T> dense(base, k);
            CSR<T> csr(base);

            for (auto v_zero : vector_zero_ratios)
            {
                cout << "    Вектор zero_ratio=" << v_zero << endl;

                auto x = generate_vector(n, v_zero);

                auto y_dense = dense * x;
                auto y_csr   = csr * x;

                if (!check_equal(y_dense, y_csr))
                {
                    cerr << "Ошибка: результаты не совпадают!\n";
                    return 1;
                }

                double dense_time = benchmark(dense, x);
                double csr_time   = benchmark(csr, x);

                cout << "      Dense: " << dense_time << " s\n";
                cout << "      CSR:   " << csr_time   << " s\n";

                out << n << ","
                    << k << ","
                    << v_zero << ","
                    << dense_time << ","
                    << csr_time << "\n";
            }
        }
    }

    out.close();
    cout << "\nРезультаты сохранены в results.csv\n";

    return 0;
}