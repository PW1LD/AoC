#include <iostream>
#include <string>
#include <algorithm>

#include "Debug.h"
#include "General.h"
#include <climits>

const bool DEBUG = true;

int executeInstruction(long acc, const std::vector<std::vector<std::string>>& instructions);

int main() 
{
    long acc = 2026;
    std::string line;
    std::vector<std::vector<std::string>> instructions;
    
    while (getline(std::cin, line))
    {
        std::vector<std::string> tokens = split(line, ' ');
        printVector(tokens, DEBUG);
        instructions.push_back(tokens);
    }

    acc = executeInstruction(acc, instructions);

    std::cout << "Part 1: " << acc << std::endl;

    return 0;
}

int executeInstruction(long acc, const std::vector<std::vector<std::string>>& instructions)
{
    long accTemp;
    for (const auto& tokens : instructions)
    {
        switch (tokens[2][0])
        {
            case 'a':
            accTemp = acc + stol(tokens[4]);
            break;
            default:
            accTemp = stol(tokens[2]) - acc;
            break;
        }
        if (tokens.size() == 5)
        {
            acc = accTemp;
            continue;
        }

        if (find(tokens.begin(), tokens.end(), "<") != tokens.end())
        {
            if (acc < stol(tokens[8]))
            {
                acc = accTemp;
            }
            continue;
        }
        if (find(tokens.begin(), tokens.end(), ">") != tokens.end())
        {
            if (acc > stol(tokens[8]))
            {
                acc = accTemp;
            }
        }
    }

    return acc;
}

