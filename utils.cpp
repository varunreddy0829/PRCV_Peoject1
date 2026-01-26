// utils.cpp
#include "utils.h"
#include <numeric>

// Constructor implementation
Filter::Filter(const std::vector<std::vector<float>>& mat) {
    matrix_ = mat;
    rows = static_cast<int>(matrix_.size());
    cols = (rows > 0) ? static_cast<int>(matrix_[0].size()) : 0;

    sum = 0;
    for (const auto& row : matrix_) {
        sum += std::accumulate(row.begin(), row.end(), 0.0f);
    }
}

const std::vector<std::vector<float>>& Filter::matrix() const {
    return matrix_;
}

const std::vector<std::vector<float>>& Filter::getDefaultFilter() {
    static const std::vector<std::vector<float>> defaultFilter = {
        {1, 2, 3, 2, 1},
        {2, 4, 8, 4, 2},
        {4, 8, 16, 8, 4},
        {2, 4, 8, 4, 2},
        {1, 2, 4, 2, 1}
    };
    return defaultFilter;
}
