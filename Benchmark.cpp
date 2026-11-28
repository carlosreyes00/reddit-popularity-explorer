//
// Created by Carlos Reyes on 11/24/26.
//

#include "Benchmark.h"
#include <chrono>

double sortAndMeasure(std::vector<Post>& posts, const SortAlgorithm algorithm, const SortField field, const bool ascending) {
    const auto start = std::chrono::steady_clock::now();

    switch (algorithm)
    {
        case SortAlgorithm::Merge:
            mergeSort(posts, field, ascending);
            break;

        case SortAlgorithm::Heap:
            heapSort(posts, field, ascending);
            break;
    }

    const auto end = std::chrono::steady_clock::now();

    return std::chrono::duration<double, std::milli>(end - start).count();
}
