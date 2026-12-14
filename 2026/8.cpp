#include <iostream>
#include <string>
#include <vector>
#include <sstream>

#include "Debug.h"
#include <cmath>

const bool DEBUG = false;

std::vector<std::string> split(const std::string& str, char delimiter);
char token(long index, std::string seed);

int main() {
    std::string line, seed;
    std::vector<int> parameters;
    long offset = 100000000000000;

    std::getline(std::cin, line);
    DebugStream(DEBUG) << line << std::endl;
    seed = split(line, ' ').back();
    DebugStream(DEBUG) << seed << std::endl;

    for (unsigned i = 0; i < 2; ++i) {
        std::getline(std::cin, line);
        DebugStream(DEBUG) << line << std::endl;
        parameters.push_back(std::stoi(split(line, ' ').back()));
        DebugStream(DEBUG) << parameters.back() << std::endl;

    }

    std::cout << "Part 1: ";
    for (long i = parameters[0]; i < parameters[0] + parameters[1]; ++i)
        std::cout << token(i, seed);
    std::cout << std::endl;
    
    std::cout << "Part 2: ";
    for (long i = offset + parameters[0]; i < offset + parameters[0] + parameters[1]; ++i)
        std::cout << token(i, seed);
    std::cout << std::endl;

    return 0;
}

std::vector<std::string> split(const std::string& str, char delimiter) {
    std::vector<std::string> tokens;
    std::string token;
    std::istringstream tokenStream(str);
    while (std::getline(tokenStream, token, delimiter)) {
        tokens.push_back(token);
    }
    return tokens;
}

char token(long index, std::string seed)
{
    DebugStream(DEBUG) << "index: " << index << ": ";
    if (index <= (long) seed.size())
    {
        DebugStream(DEBUG) << "index within seed: " << index << std::endl;
        return seed[index - 1];
    }
    index -= seed.size();
    DebugStream(DEBUG) << "adjusted index: " << index << " => ";
   
    long n = std::ceil(std::sqrt(2 * index + 0.25) - 0.5);

    DebugStream(DEBUG) << "n: " << n << std::endl;
    
    return token(n + n * (n + 1) / 2 - index, seed);
}