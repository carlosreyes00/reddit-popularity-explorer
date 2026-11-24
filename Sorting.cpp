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

