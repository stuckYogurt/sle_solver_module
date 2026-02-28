//
// Created by  Владимир Малахов on 28.02.2026.
//

#ifndef SLE_SOLVER_MODULE_VECTOR_H
#define SLE_SOLVER_MODULE_VECTOR_H

#include "Matrix.h++"

template<typename T>
std::vector<T> operator+(const std::vector<T>& a, const std::vector<T>& b) {
    if (a.size() != b.size()) {
        throw std::invalid_argument("Vectors must have the same size");
    }

    std::vector<T> result;
    result.reserve(a.size());

    for (size_t i = 0; i < a.size(); i++) {
        result.emplace_back(a[i] + b[i]);
    }

    return result;
}

template<typename T>
T operator*(const std::vector<T>& a, const std::vector<T>& b) {
    if (a.size() != b.size()) {
        throw std::invalid_argument("Vectors must have the same size");
    }

    T result;
    for (size_t i = 0; i < a.size(); i++) {
        result += a[i] * b[i];
    }

    return result;
}

template<typename T>
std::vector<T> operator*(const std::vector<int>& a, T b) {
    std::vector<T> result;
    result.reserve(a.size());

    for (size_t i = 0; i < a.size(); i++) {
        result.emplace_back(a[i] * b);
    }

    return result;
}

template<typename T>
std::vector<T> operator*(T b, const std::vector<int>& a) {
    return a*b;
}


#endif //SLE_SOLVER_MODULE_VECTOR_H
