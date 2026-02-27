//
// Created by  Владимир Малахов on 28.02.2026.
//

#ifndef SLE_SOLVER_MODULE_RESPONSE_H
#define SLE_SOLVER_MODULE_RESPONSE_H

#include <vector>

enum class SolverStatus {
    Ready,
    Success,
    Error
};

enum class SolverMethod {
    TridiagMatrix,
};

template<typename T>
struct Response {
    std::vector<T> yield;
    SolverStatus newStatus;
};

#endif //SLE_SOLVER_MODULE_RESPONSE_H
