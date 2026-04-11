// heap_sort — 이진 힙(완전 이진 트리)을 배열로 표현해 정렬
//
// std::swap 사용: <utility>

#include "heap_sort.h"

#include <utility>
#include <vector>

namespace {

// 스왑 횟수(보고서용)
long long g_swaps = 0;

void recordSwap() {
    ++g_swaps;
}

// 노드 i가 힙 규칙을 만족하도록 아래로 끌어내림 (왼쪽·오른쪽 자식 중 더 큰 쪽과 비교·스왑)
// n == 힙으로 보는 구간 크기, i == 현재 노드 인덱스
// while(true): 아래로 몇 번 내려갈지 미리 정해지지 않음 → break로 종료
void siftDown(std::vector<int>& A, int n, int i) {
    while (true) {
        int largest = i;
        // left == 왼쪽 자식 인덱스 (부모 i에 대해 2*i+1)
        const int left = 2 * i + 1;
        // right == 오른쪽 자식 인덱스 (2*i+2)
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

// 아래 인덱스부터 siftDown — 리프는 생략 가능, 내부 노드만 n/2-1 .. 0
void buildMaxHeap(std::vector<int>& A) {
    const int n = static_cast<int>(A.size());
    // n/2-1: 마지막 내부 노드(또는 마지막 원소의 부모와 동일 인덱스인 경우가 많음)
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
