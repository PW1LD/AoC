#pragma once

#include <iostream>
#include <sstream>
#include <vector>
#include <map>
#include <string>

#include "Debug.h"

using namespace std;

// input
vector<vector<char>> readCharMatrix(bool debug = false);
vector<vector<int>> readCharToIntMatrix(const std::map<char, int> charToIntMap, bool debug = false);
vector<int> readIntVector(bool debug = false);

int append(int current, int value);
std::vector<std::string> split(const std::string& str, char delimiter);


// math
long long artithmeticSum(long long start, long long stop, long long n, bool debug = false);