//
// Created by Carlos Reyes on 11/24/26.
//

#ifndef REDDIT_POPULARITY_EXPLORER_SORTING_H
#define REDDIT_POPULARITY_EXPLORER_SORTING_H

#include <vector>
#include "Post.h"

using namespace std;

enum class SortField
{
    Score,
    Comments,
    Date
};

void mergeSort(std::vector<Post>& posts, SortField field, bool ascending = false);
void heapSort (std::vector<Post>& posts, SortField field, bool ascending = false);

bool comesBefore(const Post& a, const Post& b, SortField field, bool ascending = false);

#endif //REDDIT_POPULARITY_EXPLORER_SORTING_H
