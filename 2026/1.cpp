#include <vector>
#include <algorithm>
#include <deque>
#include <climits>

#include "General.h"
#include "Debug.h"
#include <queue>

void updateMostFrequent(std::vector<pair<int, int>>& mostFrequent, int current, int count, int size);


int main() {
    bool debug = false;

    int size = 3;

    std::vector<int> input = readIntVector();

    std::sort(input.begin(), input.end());

    std::vector<pair<int, int>> mostFrequent(size, {0, 0});
    std::vector<pair<int, int>> leastFrequent(size, {0, -INT_MAX});

    int current = input[0];
    int count = 1;

    for (unsigned i = 1; i < input.size(); ++i)
    {
        if (input[i] != current)
        {
            updateMostFrequent(mostFrequent, current, count, size);
            updateMostFrequent(leastFrequent, current, -count, size);
            current = input[i];
            count = 1;
        } else {
            ++count;
        }
    }
    updateMostFrequent(mostFrequent, current, count, size);
    updateMostFrequent(leastFrequent, current, -count, size);

    printVector(mostFrequent, debug);
    printVector(leastFrequent, debug);

    int product = mostFrequent[0].first * mostFrequent[1].first * mostFrequent[2].first;
    std::cout<< "Part 1: "<< product << std::endl;
    product = leastFrequent[0].first * leastFrequent[1].first * leastFrequent[2].first;
    std::cout<< "Part 2: "<< product << std::endl << std::endl;


    return 0;

}

void updateMostFrequent(std::vector<pair<int, int>>& mostFrequent, int current, int count, int size)
{
    int i = 0;
    while (i < size && count < mostFrequent[i].second)
    {
        ++i;
    }
    if (i < size)
    {
        for (int k = size - 1; k > i; --k)
        {
            mostFrequent[k] = mostFrequent[k - 1];
        }
        mostFrequent[i] = {current, count};
    }
}