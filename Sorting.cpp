//
// Created by Carlos Reyes on 11/24/26.
//
#include "Sorting.h"

// Should post A appear before post B
bool comesBefore(const Post& a, const Post& b, const SortField field, const bool ascending) {
    long long valueA = 0;
    long long valueB = 0;

    switch (field) {
        case SortField::Score:
            valueA = a.score;
            valueB = b.score;
            break;

        case SortField::Comments:
            valueA = a.numberOfComments;
            valueB = b.numberOfComments;
            break;

        case SortField::Date:
            valueA = a.timestamp;
            valueB = b.timestamp;
            break;
    }

    // We use the Reddit ID to consistently order posts with equal values.
    if (valueA == valueB) {
        return a.redditId < b.redditId;
    }

    if (ascending) { return valueA < valueB; }
    return valueA > valueB;
}

// using namespace here to keep the helper functions private to Sorting.cpp
namespace {
    void mergeRanges(std::vector<Post>& posts, std::vector<Post>& buffer, std::size_t left, std::size_t middle, std::size_t right, SortField field, bool ascending) {
        std::size_t i = left;
        std::size_t j = middle;
        std::size_t k = left;

        // Merging the two sorted halves into the buffer...
        while (i < middle && j < right) {
            if (comesBefore(posts[j], posts[i], field, ascending)) {
                buffer[k++] = posts[j++];
            } else {
                buffer[k++] = posts[i++];
            }
        }

        // Copy any remaining posts.
        while (i < middle) {
            buffer[k++] = posts[i++];
        }

        while (j < right) {
            buffer[k++] = posts[j++];
        }

        // Copy the merged range back into the original vector.
        for (std::size_t index = left; index < right; ++index) {
            posts[index] = buffer[index];
        }
    }

    void mergeSortRange(std::vector<Post>& posts, std::vector<Post>& buffer, std::size_t left, std::size_t right, SortField field, bool ascending) {
        if (right - left <= 1) {
            return;
        }

        std::size_t middle = left + (right - left) / 2;

        mergeSortRange(posts, buffer, left, middle, field, ascending);
        mergeSortRange(posts, buffer, middle, right, field, ascending);

        mergeRanges(posts, buffer, left, middle, right, field, ascending);
    }

    void siftDown(std::vector<Post>& posts, std::size_t heapSize, std::size_t root, SortField field, bool ascending) {
        // Only indices below heapSize / 2 have children
        while (root < heapSize / 2) {
            std::size_t left = 2 * root + 1;
            std::size_t right = left + 1;
            std::size_t last = root;

            // Choose the post that belongs latest in the sorted order.
            if (comesBefore(posts[last], posts[left], field, ascending)) {
                last = left;
            }

            if (right < heapSize && comesBefore(posts[last], posts[right], field, ascending)) {
                last = right;
            }

            if (last == root) { return; }

            std::swap(posts[root], posts[last]);
            root = last;
        }
    }
}

void mergeSort(std::vector<Post>& posts, SortField field, bool ascending) {
    if (posts.size() < 2) {
        return;
    }

    std::vector<Post> buffer(posts.size());
    mergeSortRange(posts, buffer, 0, posts.size(), field, ascending);
}

void heapSort(std::vector<Post>& posts, SortField field, bool ascending) {
    const std::size_t size = posts.size();

    if (size < 2) {
        return;
    }

    // Build the heap, starting with the last parent.
    for (std::size_t i = size / 2; i > 0; --i) {
        siftDown(posts, size, i - 1, field, ascending);
    }

    // Move the root to the end and restore the remaining heap.
    for (std::size_t end = size; end > 1; --end) {
        std::swap(posts[0], posts[end - 1]);
        siftDown(posts, end - 1, 0, field, ascending);
    }
}
