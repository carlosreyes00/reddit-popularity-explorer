//
// Created by Carlos Reyes on 11/24/26.
//

#pragma once

#ifndef REDDIT_POPULARITY_EXPLORER_BENCHMARK_H
#define REDDIT_POPULARITY_EXPLORER_BENCHMARK_H

#include <vector>
#include "Post.h"
#include "Sorting.h"

enum class SortAlgorithm
{
    Merge,
    Heap
};

// Sorts posts and returns elapsed time in milliseconds.
double sortAndMeasure(std::vector<Post>& posts,
                      SortAlgorithm algorithm,
                      SortField field,
                      bool ascending = false);

#endif