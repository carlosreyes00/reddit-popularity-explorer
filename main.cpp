#include "Application.h"
#include "Benchmark.h"
#include "Parsing.h"
#include "Sorting.h"
#include <iostream>

using namespace std;

int main(int argc, char** argv) {
    cout << " COP3530 Final Project - Reddit Popularity Explorer" << endl;

    Application app;
    return app.exec(argc, argv);
}
