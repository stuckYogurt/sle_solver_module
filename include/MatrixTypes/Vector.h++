//
// Created by  Владимир Малахов on 28.02.2026.
//

#ifndef SLE_SOLVER_MODULE_VECTOR_H
#define SLE_SOLVER_MODULE_VECTOR_H

#include "cmath"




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
std::vector<T> operator*(const std::vector<T>& a, T b) {
    std::vector<T> result;
    result.reserve(a.size());

    for (size_t i = 0; i < a.size(); i++) {
        result.emplace_back(a[i] * b);
    }

    return result;
}

template<typename T>
std::vector<T> operator*(T b, const std::vector<T>& a) {
    return a*b;
}

template<typename T>
std::vector<T> operator-(const std::vector<T>& a, const std::vector<T>& b) {
    return a + b * (T)(-1);
}

template<typename T>
T norm(const std::vector<T>& v) {
    T sum = 0;
    for (auto val : v) {
        sum += val * val;
    }

    return std::sqrt(sum);
}

template<typename T>
T abs_norm(const std::vector<T>& v) {
    T sum = 0;
    for (auto val : v) {
        sum += std::abs(val);
    }

    return std::sqrt(sum);
}


#endif //SLE_SOLVER_MODULE_VECTOR_H
