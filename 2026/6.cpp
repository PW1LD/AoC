#include <iostream>
#include <algorithm>
#include <string>
#include <map>
#include <set>
#include <vector>
#include <thread>
#include <cmath>


#include <General.h>
#include <Debug.h>

const bool DEBUG = false;
std::map<int, std::vector<int>> readInput();

std::vector<int> PoI= {2026, 1, 2, 3};
std::map<int, std::pair<int, int>> absoluteCoordinates = {{1, {47, 30}}, {2, {29, 59}}, {3, {56, 35}}};
// std::map<int, std::pair<int, int>> absoluteCoordinates = {{1, {11, 20}}, {2, {10, 22}}, {3, {12, 20}}};

int main()
{
    std::map<int, std::vector<int>> grid = readInput();
    std::map<int, std::pair<int, int>> relativeCoordinates;
    std::vector<int> currentFlagged, nextFlagged;
    int currentPoint, prevPoint, startPoint = -1;

    for (const auto& [key, values] : grid)
    {
        if (values.size() == 2)
        {
            currentFlagged.push_back(key);
            startPoint = key;
            break;
        }
    }

    prevPoint = startPoint;
    currentPoint = grid[startPoint][0];
    while (currentPoint != startPoint)
    {
        currentFlagged.push_back(currentPoint);
        for (const auto& neighbor : grid[currentPoint])
        {
            if (neighbor != prevPoint && grid[neighbor].size() < 4)
            {
                prevPoint = currentPoint;
                currentPoint = neighbor;
                break;
            }
        }
    }

    int side = currentFlagged.size() / 4;

    while (grid.size() > 1)
    {
        int step = 0;
        for (const auto& point : currentFlagged)
        {
            if (find(PoI.begin(), PoI.end(), point) != PoI.end())
            {
                DebugStream(DEBUG) << "Step: " << step << " Side: " << side << endl;
                switch (step / side)
                {
                    case 0:
                        relativeCoordinates[point] = std::make_pair(-side / 2 + step % side, -side / 2);
                        break;
                    case 1:
                        // Right side
                        relativeCoordinates[point] = std::make_pair(side / 2, -side / 2 + step % side);
                        break;
                    case 2:
                        // Bottom side
                        relativeCoordinates[point] = std::make_pair(side / 2 - step % side, side / 2);
                        break;
                    case 3:
                        // Left side
                        relativeCoordinates[point] = std::make_pair(-side / 2, side / 2 - step % side);
                        break;
                }
                

            }
            for (const auto& neighbor : grid[point])
            {
                if (std::find(currentFlagged.begin(), currentFlagged.end(), neighbor) == currentFlagged.end() && std::find(nextFlagged.begin(), nextFlagged.end(), neighbor) == nextFlagged.end() && grid.find(neighbor) != grid.end())
                {
                    nextFlagged.push_back(neighbor);
                    break;
                }
            }
            grid.erase(point);
            step++;
        }
        currentFlagged = nextFlagged;
        nextFlagged.clear();
        side -= 2;
    }

    int center;

    for (const auto& [key, values] : grid)
    {
        center = key;
    }

    if (find(PoI.begin(), PoI.end(), center) != PoI.end())
    {
        relativeCoordinates[center] = std::make_pair(0, 0);
    }

    cout << "Part 1: " << center << endl;

    for (const auto& [key, coord] : relativeCoordinates)
    {
        DebugStream(DEBUG) << "Point: " << key << " Relative Coordinates: (" << coord.first << ", " << coord.second << ")" << endl;
    }

    bool orientationFound = false;
    int dx, dy;

    for (int attempt = 0; attempt < 8; ++attempt)
    {
        orientationFound = true;
        dx = absoluteCoordinates[1].first - relativeCoordinates[1].first;
        dy = absoluteCoordinates[1].second - relativeCoordinates[1].second;

        DebugStream(DEBUG) << endl << "dx: " << dx << " dy: " << dy << endl;
        DebugStream(DEBUG) << "Relative Coordinates[1]: (" << relativeCoordinates[1].first << ", " << relativeCoordinates[1].second << ")" << endl;
        DebugStream(DEBUG) << 1 << ": " << relativeCoordinates[1].first + dx << ", " << relativeCoordinates[1].second + dy << endl;
        for (int i = 2; i < 4; ++i)
        {
            DebugStream(DEBUG) << "Relative Coordinates[" << i << "]: (" << relativeCoordinates[i].first << ", " << relativeCoordinates[i].second << ")" << endl;
            DebugStream(DEBUG) << i << ": " << relativeCoordinates[i].first + dx << ", " << relativeCoordinates[i].second + dy << endl;
            DebugStream(DEBUG) << "Absolute Coordinates[" << i << "]: (" << absoluteCoordinates[i].first << ", " << absoluteCoordinates[i].second << ")" << endl;
            if (absoluteCoordinates[i].first - relativeCoordinates[i].first != dx || absoluteCoordinates[i].second - relativeCoordinates[i].second != dy)
            {
                orientationFound = false;
                // break;
            }
        }
        if (orientationFound)
        {
            break;
        }
        {
            if (attempt != 3)
            {
                for (const auto& [key, coord] : relativeCoordinates)
                {
                    relativeCoordinates[key] = std::make_pair(coord.second, -coord.first);
                }
            }
            else
            {
                for (const auto& [key, coord] : relativeCoordinates)
                {
                    relativeCoordinates[key] = std::make_pair(-coord.first, coord.second);
                }
            }
        }
    }

    if (orientationFound)
    {
         cout << "Part 2: Point " << PoI[0] << ": (" << relativeCoordinates[PoI[0]].first + dx << ", " << relativeCoordinates[PoI[0]].second + dy << ")" << endl;

    }
    else
    {
        cout << "Orientation not found" << endl;
    }

    return 0;
}

std::map<int, std::vector<int>> readInput()
{
    std::map<int, std::vector<int>> result;
    std::string line;

    while (std::getline(std::cin, line))
    {
        DebugStream(DEBUG) << line << std::endl;
        int a, b;
        unsigned i = 1;
        a = line[0] - '0';

        while (i < line.size() && isdigit(line[i]))
        {
            a = append(a, line[i] - '0');
            i++;
        }
        i++;
        while (i < line.size())
        {
            b = 0;
            while (i < line.size() && isdigit(line[i]))
            {
                b = append(b, line[i] - '0');
                i++;
            }
            i++;
            result[a].push_back(b);
            result[b].push_back(a);
        }
    }
    DebugStream(DEBUG) << std::endl;
    printMap(result, DEBUG);
    
    return result;
}