#include "heap_sort.h"

#include <utility>
#include <vector>

namespace {

long long g_swaps = 0;

void recordSwap() {
    ++g_swaps;
}

void siftDown(std::vector<int>& A, int n, int i) {
    while (true) {
        int largest = i;
        const int left = 2 * i + 1;
        const int right = 2 * i + 2;

        if (left < n && A[static_cast<size_t>(left)] > A[static_cast<size_t>(largest)]) {
            largest = left;
        }
        if (right < n && A[static_cast<size_t>(right)] > A[static_cast<size_t>(largest)]) {
            largest = right;
        }
        if (largest == i) {
            break;
        }
        std::swap(A[static_cast<size_t>(i)], A[static_cast<size_t>(largest)]);
        recordSwap();
        i = largest;
    }
}

void buildMaxHeap(std::vector<int>& A) {
    const int n = static_cast<int>(A.size());
    for (int i = n / 2 - 1; i >= 0; --i) {
        siftDown(A, n, i);
    }
}

}  // namespace

void heapSort(std::vector<int>& A) {
    g_swaps = 0;
    if (A.size() <= 1) {
        return;
    }
    buildMaxHeap(A);
    int n = static_cast<int>(A.size());
    for (int end = n - 1; end > 0; --end) {
        std::swap(A[0], A[static_cast<size_t>(end)]);
        recordSwap();
        siftDown(A, end, 0);
    }
}

long long heapSortSwapCount() {
    return g_swaps;
}

void resetHeapSortSwapCount() {
    g_swaps = 0;
}
