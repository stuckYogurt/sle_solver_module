
#ifndef SLE_SOLVER_MODULE_DIAGONALSMATRIX_H
#define SLE_SOLVER_MODULE_DIAGONALSMATRIX_H

// -------------------------
// -------------------------
// Development of this type is frozen
// -------------------------
// -------------------------


// Square matrix stored by non-zero diagonals
//template<typename T>
//class DiagonalsMatrix {
//private:
//    size_t diag_count;
//public:
//    // Count of diagonals must be uneven for defined behaviour
//    DiagonalsMatrix(const Matrix<T>& matrix, size_t diag_count)
//            : Matrix<T>(std::pair{diag_count, matrix.dimensions().second}),
//              diag_count(diag_count)
//    {
//        this->n = matrix.dimensions().first;
//        this->m = matrix.dimensions().second;
//
//        int half = static_cast<int>(diag_count) / 2;
//
//        for (int d = -half; d <= half; ++d) {
//
//            size_t len;
//
//            if (d >= 0)
//                len = std::min(this->n, this->m - d);
//            else
//                len = std::min(this->n + d, this->m);
//
//            this->m_.emplace_back();
//            this->m_.back().reserve(len);
//
//            for (size_t k = 0; k < len; ++k) {
//                size_t i = (d >= 0) ? k : k - d;
//                size_t j = (d >= 0) ? k + d : k;
//
//                this->m_.back().emplace_back(matrix(i, j));
//            }
//        }
//    }
//
//    T operator()(size_t i, size_t j) const {
//        auto diag = (signed)diag_count / 2 + (signed)j - (signed)i;
//        if (diag < 0 || diag >= diag_count) {
//            return 0;
//        }
//
//        return this->m_[diag][std::min(j, i)];
//    }
//
//
//};

#endif //SLE_SOLVER_MODULE_DIAGONALSMATRIX_H
