#include "quick_sort.h"

#include <algorithm>
#include <vector>

namespace {

constexpr int kInsertionThreshold = 10;

void insertionSort(std::vector<int>& A, int low, int high) {
    for (int i = low + 1; i <= high; ++i) {
        int key = A[static_cast<size_t>(i)];
        int j = i - 1;
        while (j >= low && A[static_cast<size_t>(j)] > key) {
            A[static_cast<size_t>(j + 1)] = A[static_cast<size_t>(j)];
            --j;
        }
        A[static_cast<size_t>(j + 1)] = key;
    }
}

void sort3(std::vector<int>& A, int a, int b, int c) {
    if (A[static_cast<size_t>(a)] > A[static_cast<size_t>(b)]) {
        std::swap(A[static_cast<size_t>(a)], A[static_cast<size_t>(b)]);
    }
    if (A[static_cast<size_t>(a)] > A[static_cast<size_t>(c)]) {
        std::swap(A[static_cast<size_t>(a)], A[static_cast<size_t>(c)]);
    }
    if (A[static_cast<size_t>(b)] > A[static_cast<size_t>(c)]) {
        std::swap(A[static_cast<size_t>(b)], A[static_cast<size_t>(c)]);
    }
}

int partitionLomuto(std::vector<int>& A, int low, int high) {
    const int mid = low + (high - low) / 2;
    sort3(A, low, mid, high);
    std::swap(A[static_cast<size_t>(mid)], A[static_cast<size_t>(high)]);

    const int pivot = A[static_cast<size_t>(high)];
    int i = low;
    for (int j = low; j < high; ++j) {
        if (A[static_cast<size_t>(j)] <= pivot) {
            std::swap(A[static_cast<size_t>(i)], A[static_cast<size_t>(j)]);
            ++i;
        }
    }
    std::swap(A[static_cast<size_t>(i)], A[static_cast<size_t>(high)]);
    return i;
}

void quickSortImpl(std::vector<int>& A, int low, int high) {
    if (low >= high) {
        return;
    }
    if (high - low + 1 <= kInsertionThreshold) {
        insertionSort(A, low, high);
        return;
    }

    const int p = partitionLomuto(A, low, high);
    quickSortImpl(A, low, p - 1);
    quickSortImpl(A, p + 1, high);
}

}  // namespace

void quickSort(std::vector<int>& A) {
    if (A.size() <= 1) {
        return;
    }
    quickSortImpl(A, 0, static_cast<int>(A.size()) - 1);
}
