//
// Created by Dylan Wells on 11/24/26.
//

#pragma once

#ifndef REDDIT_POPULARITY_EXPLORER_PARSING_H
#define REDDIT_POPULARITY_EXPLORER_PARSING_H

#include <vector>
#include "Post.h"

using namespace std;

std::vector<Post> parseSubmissions(std::string file_path);

#endif //REDDIT_POPULARITY_EXPLORER_PARSING_H
