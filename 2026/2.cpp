#include <map>
#include <vector>
#include <algorithm>

#include "General.h"
#include "Debug.h"

const bool DEBUG = false;

const std::map<char, int> COLOURS = 
{
    {'r', 6},
    {'o', 1},
    {'y', 2},
    {'g', 3},
    {'b', 4},
    {'v', 5}
};

int totalDistance(std::vector<int> positions);

int main() 
{
    
    ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);

    char c;

    std::vector<int> nextPositions;
    int distanceMoved;
    int nextPosition;

    while (cin >> c)
    {
        nextPosition = COLOURS.at(c);
        nextPositions.push_back(nextPosition);
    }

    // Part 1
    distanceMoved = totalDistance(nextPositions);
    cout << "Part 1: " << distanceMoved << endl;

    // Part 2
    sort(nextPositions.begin(), nextPositions.end());
    reverse(nextPositions.begin(), nextPositions.end());
    printVector(nextPositions, DEBUG);
    distanceMoved = totalDistance(nextPositions);
    cout << "Part 2: " << distanceMoved << endl;

    return 0;
}

int totalDistance(std::vector<int> positions)
{
    int currentPosition = 6;
    int distanceMoved = 0;
    int nextPosition;
    for (unsigned i = 0; i < positions.size(); i++)
    {
        nextPosition = positions[i];
        distanceMoved += nextPosition==currentPosition? 6 : (nextPosition + 6 - currentPosition) % 6;
        DebugStream(DEBUG) << "Moving from " << currentPosition << " to " << nextPosition << " Total distance: " << distanceMoved << endl;
        currentPosition = nextPosition;
    }
    return distanceMoved;
}