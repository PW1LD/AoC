#include <map>
#include <vector>
#include <algorithm>
#include <climits>

#include "General.h"
#include "Debug.h"

const bool DEBUG = false;

const std::map<char, int> COLOURS = 
{
    {'r', 0},
    {'o', 1},
    {'y', 2},
    {'g', 3},
    {'b', 4},
    {'v', 5}
};

int main() {
    
    ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);

    char c;
    int nextPosition;
    int currentPosition = 0;
    int distanceMoved = 0;

    while (cin >> c)
    {
        nextPosition = COLOURS.at(c);
        distanceMoved += nextPosition==currentPosition? 6 : (nextPosition + 6 - currentPosition) % 6;
        DebugStream(DEBUG) << "Moving from " << currentPosition << " to " << nextPosition << " Total distance: " << distanceMoved << endl;
        currentPosition = nextPosition;
    }

    cout << "Part 1: " << distanceMoved << endl;
    return 0;
}