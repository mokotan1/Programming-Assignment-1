#include "input_gen.h"

#include <algorithm>
#include <random>
#include <stdexcept>
#include <vector>

std::vector<int> generateUnique(int n, int seed) {
    if (n <= 0) {
        return {};
    }

    const int upper = 10 * n;
    std::vector<int> pool(static_cast<size_t>(upper));
    for (int i = 0; i < upper; ++i) {
        pool[static_cast<size_t>(i)] = i + 1;
    }

    std::mt19937 rng(static_cast<std::mt19937::result_type>(seed));
    std::shuffle(pool.begin(), pool.end(), rng);

    pool.resize(static_cast<size_t>(n));
    return pool;
}

std::vector<int> generateNonUnique(int n, int maxVal, int seed) {
    if (n <= 0) {
        return {};
    }
    if (maxVal < 0) {
        throw std::invalid_argument("generateNonUnique: maxVal must be non-negative");
    }

    std::vector<int> out(static_cast<size_t>(n));
    std::mt19937 rng(static_cast<std::mt19937::result_type>(seed));
    std::uniform_int_distribution<int> dist(0, maxVal);

    for (int i = 0; i < n; ++i) {
        out[static_cast<size_t>(i)] = dist(rng);
    }
    return out;
}
