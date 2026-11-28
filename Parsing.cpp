//
// Created by Dylan Wells on 11/24/26.
//

#include "Parsing.h"
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>

using namespace std;

//Returns a vector containing every post in submissions.csv
std::vector<Post> parseSubmissions(std::string file_path) {
	std::vector<Post> posts;
	std::ifstream submissions(file_path);
	std::string line;

	if (!submissions.is_open()) {
		cout << "File could not be opened" << endl;
		return posts;
	}
	
	//Read header
	std::getline(submissions, line);

	//for (int i = 0; i < 53000; i++) {
	//	std::getline(submissions, line);
	//}

	while (std::getline(submissions, line)) {
		Post newPost;
		std::stringstream ss(line);
		std::string data;

		//Read Image ID
		std::getline(ss, data, ',');
		newPost.imageId = stoi(data);

		//Read Unixtime
		std::getline(ss, data, ',');
		newPost.timestamp = stoll(data);

		//Read Rawtime (unused)
		std::getline(ss, data, ',');

		//Read Title
		std::string s = ss.str();
		int count = 0;
		int i = 0;
		for (i; i < s.length(); i++) {
			if (s[i] == ',') {
				count += 1;
				if (count >= 3) {
					i++;
					break;
				}	
			}
		}

		if (ss.str()[i] == '"') {
			std::getline(ss, data, '"');
			std::getline(ss, data, '"');
			newPost.title = data;
			std::getline(ss, data, ',');
		}
		else {
			std::getline(ss, data, ',');
			newPost.title = data;
		}

		//Read Total Votes (unused)
		std::getline(ss, data, ',');

		//Read Reddit ID
		std::getline(ss, data, ',');
		newPost.redditId = data;

		//Read Number of Upvotes (unused)
		std::getline(ss, data, ',');

		//Read Subreddit
		std::getline(ss, data, ',');
		newPost.subreddit = data;

		//Read Number of Downvotes (unused)
		std::getline(ss, data, ',');

		//Read Localtime (unused)
		std::getline(ss, data, ',');

		//Read Score
		std::getline(ss, data, ',');
		newPost.score = stoi(data);

		//Read Number of Comments
		std::getline(ss, data, ',');
		newPost.numberOfComments = stoi(data);

		posts.push_back(newPost);
	}

	return posts;
}
