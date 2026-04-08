#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <vector>

#include "counting_sort.h"
#include "heap_sort.h"
#include "input_gen.h"
#include "merge_sort.h"
#include "quick_sort.h"
#include "radix_sort.h"

namespace {

using Clock = std::chrono::high_resolution_clock;

long long medianMicros(std::vector<long long> samples) {
    std::sort(samples.begin(), samples.end());
    return samples[samples.size() / 2];
}

void printSeparator() {
    std::cout << std::string(100, '-') << '\n';
}

}  // namespace

int main() {
    constexpr int kSeed = 42;
    constexpr int kRuns = 3;

    std::cout << std::fixed << std::setprecision(0);
    printSeparator();
    std::cout << "sort_benchmark — times in microseconds (median of " << kRuns << " runs, -O0)\n";
    printSeparator();

    const std::vector<int> comparisonSizes = {1000, 5000, 10000, 50000};
    const std::vector<int> distributionSizes = {10000, 50000, 100000, 500000};

    std::cout << "\nComparison sorts (unique integers, Fisher–Yates [1, 10n])\n";
    printSeparator();
    std::cout << std::setw(14) << "Algorithm"
              << std::setw(12) << "n=1000"
              << std::setw(12) << "n=5000"
              << std::setw(12) << "n=10000"
              << std::setw(12) << "n=50000"
              << '\n';
    printSeparator();

    auto printTimeRow = [&](const char* name, const std::vector<long long>& cells) {
        std::cout << std::setw(14) << name;
        for (long long v : cells) {
            std::cout << std::setw(12) << static_cast<double>(v);
        }
        std::cout << '\n';
    };

    std::vector<long long> quickTimes;
    std::vector<long long> mergeTimes;
    std::vector<long long> heapTimes;

    for (int n : comparisonSizes) {
        const std::vector<int> base = generateUnique(n, kSeed);

        {
            std::vector<long long> samples;
            for (int r = 0; r < kRuns; ++r) {
                std::vector<int> A = base;
                const auto t0 = Clock::now();
                quickSort(A);
                const auto t1 = Clock::now();
                samples.push_back(
                    std::chrono::duration_cast<std::chrono::microseconds>(t1 - t0).count());
                if (!std::is_sorted(A.begin(), A.end())) {
                    std::cerr << "quickSort failed verification at n=" << n << '\n';
                    return 1;
                }
            }
            quickTimes.push_back(medianMicros(samples));
        }

        {
            std::vector<long long> samples;
            for (int r = 0; r < kRuns; ++r) {
                std::vector<int> A = base;
                const auto t0 = Clock::now();
                mergeSort(A);
                const auto t1 = Clock::now();
                samples.push_back(
                    std::chrono::duration_cast<std::chrono::microseconds>(t1 - t0).count());
                if (!std::is_sorted(A.begin(), A.end())) {
                    std::cerr << "mergeSort failed verification at n=" << n << '\n';
                    return 1;
                }
            }
            mergeTimes.push_back(medianMicros(samples));
        }

        {
            std::vector<long long> samples;
            for (int r = 0; r < kRuns; ++r) {
                std::vector<int> A = base;
                const auto t0 = Clock::now();
                heapSort(A);
                const auto t1 = Clock::now();
                samples.push_back(
                    std::chrono::duration_cast<std::chrono::microseconds>(t1 - t0).count());
                if (!std::is_sorted(A.begin(), A.end())) {
                    std::cerr << "heapSort failed verification at n=" << n << '\n';
                    return 1;
                }
            }
            heapTimes.push_back(medianMicros(samples));
        }
    }

    printTimeRow("Quick Sort", quickTimes);
    printTimeRow("Merge Sort", mergeTimes);
    printTimeRow("Heap Sort", heapTimes);

    std::cout << "\nNon-comparison sorts (uniform [0, maxVal], times only for applicable n)\n";
    printSeparator();
    std::cout << std::setw(14) << "Algorithm"
              << std::setw(12) << "n=10k"
              << std::setw(12) << "n=50k"
              << std::setw(12) << "n=100k"
              << std::setw(12) << "n=500k"
              << '\n';
    printSeparator();

    std::vector<long long> countTimes;
    std::vector<long long> radixTimes;

    for (int n : distributionSizes) {
        {
            const std::vector<int> base = generateNonUnique(n, 1000, kSeed);
            std::vector<long long> samples;
            for (int r = 0; r < kRuns; ++r) {
                const std::vector<int> A = base;
                const auto t0 = Clock::now();
                const std::vector<int> out = countingSort(A, 1000);
                const auto t1 = Clock::now();
                samples.push_back(
                    std::chrono::duration_cast<std::chrono::microseconds>(t1 - t0).count());
                if (!std::is_sorted(out.begin(), out.end())) {
                    std::cerr << "countingSort failed verification at n=" << n << '\n';
                    return 1;
                }
            }
            countTimes.push_back(medianMicros(samples));
        }

        {
            const std::vector<int> base = generateNonUnique(n, 99999, kSeed);
            std::vector<long long> samples;
            for (int r = 0; r < kRuns; ++r) {
                const std::vector<int> A = base;
                const auto t0 = Clock::now();
                const std::vector<int> out = radixSort(A);
                const auto t1 = Clock::now();
                samples.push_back(
                    std::chrono::duration_cast<std::chrono::microseconds>(t1 - t0).count());
                if (!std::is_sorted(out.begin(), out.end())) {
                    std::cerr << "radixSort failed verification at n=" << n << '\n';
                    return 1;
                }
            }
            radixTimes.push_back(medianMicros(samples));
        }
    }

    std::cout << std::setw(14) << "Counting Sort";
    for (long long v : countTimes) {
        std::cout << std::setw(12) << static_cast<double>(v);
    }
    std::cout << '\n';

    std::cout << std::setw(14) << "Radix Sort";
    for (long long v : radixTimes) {
        std::cout << std::setw(12) << static_cast<double>(v);
    }
    std::cout << '\n';

    std::cout << "\nDiagnostics (single run on same seed as above)\n";
    printSeparator();

    for (size_t i = 0; i < comparisonSizes.size(); ++i) {
        const int n = comparisonSizes[i];
        const std::vector<int> base = generateUnique(n, kSeed);

        std::vector<int> Aq = base;
        quickSort(Aq);

        std::vector<int> Am = base;
        mergeSort(Am);
        const long long mergeCmp = mergeSortComparisonCount();

        std::vector<int> Ah = base;
        heapSort(Ah);
        const long long heapSw = heapSortSwapCount();

        const double nlog2n = n * std::log2(static_cast<double>(n));

        std::cout << "n=" << n << "  merge comparisons: " << mergeCmp
                  << "  (n log2 n ~ " << static_cast<int64_t>(std::llround(nlog2n)) << ")"
                  << "  heap swaps: " << heapSw << '\n';
    }

    printSeparator();
    std::cout << "Done.\n";
    return 0;
}
