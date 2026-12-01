#include <vector>
#include <algorithm>
#include <deque>

#include "General.h"
#include "Debug.h"
#include <queue>

void updateCount(std::vector<pair<int, int>>& mostFrequent, int current, int count, int size);


int main() {
    bool debug = true;

    int size = 3;

    std::vector<int> input = readIntVector();

    std::sort(input.begin(), input.end());

    std::vector<pair<int, int>> mostFrequent(size, {0, 0});

    int current = input[0];
    int count = 1;

    for (unsigned i = 1; i < input.size(); ++i)
    {
        if (input[i] != current)
        {
            updateCount(mostFrequent, current, count, size);
            current = input[i];
            count = 1;
        } else {
            ++count;
        }
    }
    updateCount(mostFrequent, current, count, size);

    printVector(mostFrequent, debug);

    int product = mostFrequent[0].first * mostFrequent[1].first * mostFrequent[2].first;
    std::cout<< product << std::endl;

    return 0;

}

void updateCount(std::vector<pair<int, int>>& mostFrequent, int current, int count, int size)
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