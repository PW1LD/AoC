#include <iostream>
#include <algorithm>
#include <vector>
#include <map>
#include <set>
#include <string>

#include "General.h"
#include "Debug.h"

class Point;

class Bridge
{
public:
    Bridge(Point* leftPoint, Point* centerPoint, Point* rightPoint) 
        : leftPoint(leftPoint), centerPoint(centerPoint), rightPoint(rightPoint) {}

    void processBridge(std::vector<Point*>& toProcess) const;

    int compareTo(const Bridge& other) const 
    {
        switch (countPointsOnBridge(other)) 
        {
            case 0:
            case 1:
                return 0;
            case 2:
                if(!pointOnBridge(other.centerPoint))
                {
                    // the center points of the bridges have the same coordinate
                    return 1;
                }
                if (centerPoint == other.centerPoint)
                {
                    if (!pointOnBridge(other.leftPoint))
                    {
                        // the left points of the bridges have the same coordinate
                        if (rightPoint == other.rightPoint)
                            return 2;
                        return 3;
                    }
                    // the right points of the bridges have the same coordinate
                    if (leftPoint == other.leftPoint)
                        return 4;
                    return 5;
                }
                

                
                return 5;
            case 3:
                if (centerPoint == other.centerPoint)
                    // duplicate bridge, does not provide new information
                    return 0;
                // different center point => all points must have the same coordinate
                return 4;

            default:
                return 0;
        }
    }
    bool pointOnBridge(const Point* point) const 
    {
        return point == leftPoint || point == centerPoint || point == rightPoint;
    }

    int countPointsOnBridge(const Bridge& other) const 
    {
        int count = 0;
        for (const auto& point : {other.leftPoint, other.centerPoint, other.rightPoint}) 
        {
            if (pointOnBridge(point)) 
            {
                count++;
            }
        }
        return count;
    }
    
    Point* leftPoint;
    Point* centerPoint;
    Point* rightPoint;
};

class Point
{
public:
    Point(string name) : name(name), coordinates(nullptr), prev(this), next(this), distanceNext({0,0}) {}
    
    string name;
    std::pair<int, int>* coordinates;
    Point* prev;
    Point* next;
    std::pair<int, int> distanceNext;

    std::vector<Bridge*> bridges;

    bool operator==(const Point& other) const
    {
        return name == other.name;
    }
};

void Bridge::processBridge(std::vector<Point*>& toProcess) const
{
    if (leftPoint->coordinates && centerPoint->coordinates && rightPoint->coordinates)
    {
        return;
    }
    if (leftPoint->coordinates && centerPoint->coordinates)
    {
        rightPoint->coordinates = new std::pair<int, int>(
            2 * (centerPoint->coordinates->first - leftPoint->coordinates->first) + leftPoint->coordinates->first,
            2 * (centerPoint->coordinates->second - leftPoint->coordinates->second) + leftPoint->coordinates->second
        );
        toProcess.push_back(rightPoint);
        return;
    }
    if (centerPoint->coordinates && rightPoint->coordinates)
    {
        leftPoint->coordinates = new std::pair<int, int>(
            2 * (centerPoint->coordinates->first - rightPoint->coordinates->first) + rightPoint->coordinates->first,
            2 * (centerPoint->coordinates->second - rightPoint->coordinates->second) + rightPoint->coordinates->second
        );
        toProcess.push_back(leftPoint);
        return;
    }
    if (leftPoint->coordinates && rightPoint->coordinates)
    {
        centerPoint->coordinates = new std::pair<int, int>(
            (leftPoint->coordinates->first + rightPoint->coordinates->first) / 2,
            (leftPoint->coordinates->second + rightPoint->coordinates->second) / 2
        );
        toProcess.push_back(centerPoint);
        return;
    }
}

void processInput(std::map<string, Point>& points, std::vector<Point*>& toProcess);
void link(Point* p1, Point* p2, std::pair<int, int> distance);

const bool DEBUG = false;


int main ()
{
    std::map<string, Point> points;
    std::vector<Point*> toProcess;
    std::set<Point*> processedPoints;

    processInput(points, toProcess);

    Point& shovel = points.try_emplace("SHOVEL", "SHOVEL").first->second;
    Point& x = points.try_emplace("X", "X").first->second;

    while (toProcess.size() > 0) 
    {
        Point* point = toProcess.front();
        toProcess.erase(toProcess.begin());
        // if (processedPoints.count(point)) 
        //     continue;
        Point* processPoint = point;

        std::cout << std::endl << "Loop" << std::endl;
        std::pair<int, int> processCoordinates = *point->coordinates;
        do {
            cout << "Processing point: " << processPoint->name << std::endl;

            if (processPoint->coordinates)
                *processPoint->coordinates = processCoordinates;
            else
                processPoint->coordinates = new std::pair<int, int>(processCoordinates);

            for (Bridge* b : processPoint->bridges) {
                b->processBridge(toProcess);
            }

            processCoordinates.first += processPoint->distanceNext.first;
            processCoordinates.second += processPoint->distanceNext.second;
            processPoint = processPoint->next;
            processedPoints.insert(processPoint);
        } while (processPoint != point);
    }

    bool missingCoordinates = false;
    if (shovel.coordinates)
        std::cout << "Part 1: " << shovel.coordinates->first << ", " << shovel.coordinates->second << std::endl;
    else
    {
        std::cerr << "Part 1: SHOVEL coordinates are unknown" << std::endl;
        missingCoordinates = true;
    }
    if (x.coordinates)
        std::cout << "Part 2: " << x.coordinates->first << ", " << x.coordinates->second << std::endl;
    else
    {
        std::cerr << "Part 2: X coordinates are unknown" << std::endl;
        missingCoordinates = true;
    }

    Point* point = &x;

    do
    {
        cout << "Visiting point: " << point->name << std::endl;
        for (Bridge* b : point->bridges) {
            cout << "  Bridge: " << b->leftPoint->name << " - " << b->centerPoint->name << " - " << b->rightPoint->name << std::endl;
        }
        cout << "Distance to next: " << point->distanceNext.first << ", " << point->distanceNext.second << std::endl;
        point = point->next;
    } while (point != &x);

    cout << processedPoints.size() << " points processed" << std::endl;
    

    return missingCoordinates ? 1 : 0;
}

void processInput(std::map<string, Point>& points, std::vector<Point*>& newKnownPoints)
{
    string line;
    while (getline(cin, line)) {
        std::vector<std::string> tokens = split(line, ' ');
        std::vector<std::string> coordinates;
        switch (tokens[2][0]) {
            case 'a': { // "at"
                coordinates = split(tokens[3], ',');
                auto [pointIt, inserted] = points.try_emplace(tokens[0], tokens[0]);
                Point& point = pointIt->second;
                point.coordinates = new std::pair<int, int>(stoi(coordinates[0]), stoi(coordinates[1]));
                newKnownPoints.push_back(&point);
                break;
            }
            case 'b': { // "between"
                auto [pointIt, inserted] = points.try_emplace(tokens[0], tokens[0]);
                Point& centerPoint = pointIt->second;
                auto [pointIt1, inserted1] = points.try_emplace(tokens[3], tokens[3]);
                Point& leftPoint = pointIt1->second;
                auto [pointIt2, inserted2] = points.try_emplace(tokens[5], tokens[5]);
                Point& rightPoint = pointIt2->second;

                Bridge* bridge = new Bridge(&leftPoint, &centerPoint, &rightPoint);

                for (Point* p : {&leftPoint, &centerPoint, &rightPoint}) {
                    for (Bridge* b : p->bridges) {
                        switch (b->compareTo(*bridge))
                        {
                            case 1:
                                link(bridge->centerPoint, b->centerPoint, {0,0});
                                break;
                            case 2:
                                link(bridge->leftPoint, b->leftPoint, {0,0});
                                break;
                            case 3:
                                link(bridge->leftPoint, b->rightPoint, {0,0});
                                break;
                            case 4:
                                link(bridge->rightPoint, b->rightPoint, {0,0});
                                break;
                            case 5:
                                link(bridge->rightPoint, b->leftPoint, {0,0});
                                break;
                            default:
                                break;
                        }
                    }
                    p->bridges.push_back(bridge);
                }
                break;
            }
            default: {
                auto [pointIt, inserted] = points.try_emplace(tokens[0], tokens[0]);
                Point& a = pointIt->second;
                auto [pointIt1, inserted1] = points.try_emplace(tokens[4], tokens[4]);
                Point& b = pointIt1->second;
                std::pair<int, int> distance = {stoi(split(tokens[2], ',')[0]), stoi(split(tokens[2], ',')[1])};
                link(&b, &a, distance);
                break;
            }
        }
    }
}

void link(Point* p1, Point* p2, std::pair<int, int> distance)
{
    Point* nextPoint = p1;
    do {
        if (nextPoint == p2) {
            return;
        }
        nextPoint = nextPoint->next;
    } while (nextPoint != p1);
    nextPoint = p1->next;
    Point* prevPoint = p2->prev;

    int nextdx = p1->distanceNext.first;
    int nextdy = p1->distanceNext.second;
    int prevdx = p2->prev->distanceNext.first;
    int prevdy = p2->prev->distanceNext.second;

    p1->next = p2;
    p2->prev = p1;
    p1->distanceNext = distance;
    
    prevPoint->next = nextPoint;
    nextPoint->prev = prevPoint;
    prevPoint->distanceNext = {prevdx + nextdx - distance.first, prevdy + nextdy - distance.second};

    return;

}