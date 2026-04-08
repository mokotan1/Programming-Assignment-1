#include "counting_sort.h"

#include <stdexcept>
#include <vector>

std::vector<int> countingSort(const std::vector<int>& A, int maxVal) {
    if (A.empty()) {
        return {};
    }
    if (maxVal < 0) {
        throw std::invalid_argument("countingSort: maxVal must be non-negative");
    }

    for (int v : A) {
        if (v < 0 || v > maxVal) {
            throw std::invalid_argument("countingSort: value out of [0, maxVal] range");
        }
    }

    const size_t k = static_cast<size_t>(maxVal) + 1;
    std::vector<int> count(k, 0);

    for (int v : A) {
        ++count[static_cast<size_t>(v)];
    }

    for (size_t i = 1; i < k; ++i) {
        count[i] += count[i - 1];
    }

    std::vector<int> output(A.size());
    for (int idx = static_cast<int>(A.size()) - 1; idx >= 0; --idx) {
        const int v = A[static_cast<size_t>(idx)];
        const size_t pos = static_cast<size_t>(v);
        const int dest = count[pos] - 1;
        output[static_cast<size_t>(dest)] = v;
        count[pos] = dest;
    }

    return output;
}
