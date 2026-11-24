//
// Created by Carlos Reyes on 11/24/26.
//

#ifndef REDDIT_POPULARITY_EXPLORER_POST_H
#define REDDIT_POPULARITY_EXPLORER_POST_H

#include <string>

using namespace std;

struct Post {
    int imageId;
    string redditId;
    string title;
    string subreddit;

    int score = 0;
    int numberOfComments = 0;
    long long timestamp = 0; // (unixtime)
};


#endif //REDDIT_POPULARITY_EXPLORER_POST_H
