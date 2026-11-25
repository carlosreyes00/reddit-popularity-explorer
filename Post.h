//
// Created by Carlos Reyes on 11/24/26.
//

#pragma once

#ifndef REDDIT_POPULARITY_EXPLORER_POST_H
#define REDDIT_POPULARITY_EXPLORER_POST_H

#include <string>

struct Post {
    int imageId = 0;
    std::string redditId;
    std::string title;
    std::string subreddit;

    int score = 0;
    int numberOfComments = 0;
    long long timestamp = 0; // (unixtime)

    Post() = default;

    Post(int imageId, std::string redditId, std::string title, std::string subreddit, int score, int numberOfComments, long long timestamp)
        : imageId(imageId), redditId(redditId), title(title), subreddit(subreddit), score(score), numberOfComments(numberOfComments), timestamp(timestamp) {}
};


#endif //REDDIT_POPULARITY_EXPLORER_POST_H
