#include "merge_sort.h"

#include <vector>

namespace {

long long g_comparisons = 0;

void merge(std::vector<int>& A, std::vector<int>& aux, int left, int mid, int right) {
    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right) {
        ++g_comparisons;
        if (A[static_cast<size_t>(i)] <= A[static_cast<size_t>(j)]) {
            aux[static_cast<size_t>(k++)] = A[static_cast<size_t>(i++)];
        } else {
            aux[static_cast<size_t>(k++)] = A[static_cast<size_t>(j++)];
        }
    }
    while (i <= mid) {
        aux[static_cast<size_t>(k++)] = A[static_cast<size_t>(i++)];
    }
    while (j <= right) {
        aux[static_cast<size_t>(k++)] = A[static_cast<size_t>(j++)];
    }
    for (int t = left; t <= right; ++t) {
        A[static_cast<size_t>(t)] = aux[static_cast<size_t>(t)];
    }
}

void mergeSortImpl(std::vector<int>& A, std::vector<int>& aux, int left, int right) {
    if (left >= right) {
        return;
    }
    const int mid = left + (right - left) / 2;
    mergeSortImpl(A, aux, left, mid);
    mergeSortImpl(A, aux, mid + 1, right);
    merge(A, aux, left, mid, right);
}

}  // namespace

void mergeSort(std::vector<int>& A) {
    g_comparisons = 0;
    if (A.size() <= 1) {
        return;
    }
    std::vector<int> aux(A.size());
    mergeSortImpl(A, aux, 0, static_cast<int>(A.size()) - 1);
}

long long mergeSortComparisonCount() {
    return g_comparisons;
}

void resetMergeSortComparisonCount() {
    g_comparisons = 0;
}
