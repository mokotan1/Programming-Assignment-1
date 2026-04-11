#include "radix_sort.h"
#include <algorithm>

#include <stdexcept>
#include <vector>

namespace {

    constexpr int kRadixBase = 10;

    int digitCountForMaxVal(int maxVal) {
        if(maxVal < 0){
            throw std::invalid_argument("radixSort: negative maxVal");
        }
        if(maxVal == 0){
            return 1;
        }
    }

    void stableCountingSortByDigit(std::vector<int>& A, int exp) {
        const size_t n = A.size();
        std::vector<int> count(static_cast<size_t>(kRadixBase), 0);

        for(size_t i = 0; i < n; ++i){
            const int digit = (A[static_cast<size_t>(i)] / exp) % kRadixBase;
            ++count[static_cast<size_t>(digit)];
        }
        for(int i = 1; i < kRadixBase; ++i){
            count[static_cast<size_t>(i)] += count[static_cast<size_t>(i - 1)];
        }
        std::vector<int> output(n);
        for(int idx = static_cast<int>(n) - 1; idx >= 0; --idx){
            const int digit = (A[static_cast<size_t>(idx)] / exp) % kRadixBase;
            const int dest = count[static_cast<size_t>(digit)] - 1;
            output[static_cast<size_t>(dest)] = A[static_cast<size_t>(idx)];
            count[static_cast<size_t>(digit)] = dest;
        }
        A.swap(output);
    }
    
std::vector<int> radixSort(const std::vector<int>& A) {
    if(A.empty()){
        return{};
    }
    for(int v : A){
        if(v < 0){
            throw std::invalid_argument("radixSort: negative values not supported");
        }
    }
    const int maxElem = *std::max_element(A.begin(), A.end());
}

    const int d = digitCountForMaxVal(maxElem);
    std::vector<int> work = A;
    int exp = 1;
    for(int pass = 0; pass < d; ++pass){
        stableCountingSortByDigit(work, exp);
        exp *= kRadixBase;
    }
    return work;

}  // namespace
