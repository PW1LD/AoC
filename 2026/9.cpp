

#include "Debug.h"
#include "General.h"
#include <algorithm>

const bool DEBUG = false;

void addPadding(std::vector<std::vector<char>>& grid);
void removePadding(std::vector<std::vector<char>>& grid);
void setTrace(std::pair<int, int> point, std::vector<std::vector<char>>& grid, std::set<std::pair<int, int>>& toVisit);
void neighbors(std::pair<int, int> point, std::vector<std::vector<char>>& grid, std::set<int>& blocked, std::set<int>& open);

int main()
{
    std::vector<std::vector<char>> grid = readCharMatrix();
    std::map<char, int> m = {{'|', 2}, {'-', 3}, {'F', 5}, {'7', 7}, {'L', 11}, {'J', 13}, {'.', 0}, {'#', 0}};

    addPadding(grid);
    printMatrix(grid, DEBUG);
    std::set<std::pair<int, int>> toVisit, nextToVisit;

    for (unsigned i = 0; i < grid.size(); ++i)
        for (unsigned j = 0; j < grid[i].size(); ++j)
        {
            setTrace(std::pair<int, int>(i, j), grid, toVisit);
        }

    while (!toVisit.empty())
    {
        for (auto point : toVisit)
            setTrace(point, grid, nextToVisit);
        toVisit = nextToVisit;
        nextToVisit.clear();
    }

    removePadding(grid);
    printMatrix(grid, DEBUG);

    long time = 0;

    for (unsigned i = 0; i < grid.size(); ++i)
    {
        for (unsigned j = 0; j < grid[i].size(); ++j)
        {
            time += m[grid[i][j]] * (1 + i + 1000 * j);
        }
    }
    std::cout << "Part 1: " << time << std::endl;

    return 0;
}

void addPadding(std::vector<std::vector<char>>& grid)
{
    grid.insert(grid.begin(), std::vector<char>(grid[0].size(), '#'));
    for (auto& row : grid)
    {
        row.insert(row.begin(), '#');
        row.push_back('#');
    }
    grid.push_back(std::vector<char>(grid[0].size(), '#'));
}

void removePadding(std::vector<std::vector<char>>& grid)
{
    grid.pop_back();
    grid.erase(grid.begin());
    for (auto& row : grid)
    {
        row.pop_back();
        row.erase(row.begin());
    }
}

void setTrace(std::pair<int, int> point, std::vector<std::vector<char>>& grid, std::set<std::pair<int, int>>& toVisit)
{
    if (grid[point.first][point.second] != '.')
        return;

    std::set<int> blocked, open;
    neighbors(point, grid, blocked, open);

    if (blocked.size() == 2)
    {
        if (blocked.count(0) && blocked.count(1))
        {
            // above and left are blocked
            grid[point.first][point.second] = 'F';
            toVisit.insert(std::pair<int, int>(point.first + 1, point.second));
            toVisit.insert(std::pair<int, int>(point.first, point.second + 1));
            return;
        }
        if (blocked.count(0) && blocked.count(2))
        {
            // above and below are blocked
            grid[point.first][point.second] = '-';
            toVisit.insert(std::pair<int, int>(point.first, point.second - 1));
            toVisit.insert(std::pair<int, int>(point.first, point.second + 1));
            return;
        }
        if (blocked.count(0) && blocked.count(3))
        {
            // above and right are blocked
            grid[point.first][point.second] = '7';
            toVisit.insert(std::pair<int, int>(point.first + 1, point.second));
            toVisit.insert(std::pair<int, int>(point.first, point.second - 1));
            return;
        }
        if (blocked.count(1) && blocked.count(2))
        {
            // left and below are blocked
            grid[point.first][point.second] = 'L';
            toVisit.insert(std::pair<int, int>(point.first - 1, point.second));
            toVisit.insert(std::pair<int, int>(point.first, point.second + 1));
            return;
        }
        if (blocked.count(1) && blocked.count(3))
        {
            // left and right are blocked
            grid[point.first][point.second] = '|';
            toVisit.insert(std::pair<int, int>(point.first + 1, point.second));
            toVisit.insert(std::pair<int, int>(point.first - 1, point.second));
            return;
        }
        if (blocked.count(2) && blocked.count(3))
        {
            // below and right are blocked
            grid[point.first][point.second] = 'J';
            toVisit.insert(std::pair<int, int>(point.first - 1, point.second));
            toVisit.insert(std::pair<int, int>(point.first, point.second - 1));
            return;
        }
        return;
    }
    if (open.size() == 2)
    {
        if (open.count(0) && open.count(1))
        {
            // above and left are open
            grid[point.first][point.second] = 'J';
            toVisit.insert(std::pair<int, int>(point.first + 1, point.second));
            toVisit.insert(std::pair<int, int>(point.first, point.second + 1));
            return;
        }
        if (open.count(0) && open.count(2))
        {
            // above and below are open
            grid[point.first][point.second] = '|';
            toVisit.insert(std::pair<int, int>(point.first, point.second - 1));
            toVisit.insert(std::pair<int, int>(point.first, point.second + 1));
            return;
        }
        if (open.count(0) && open.count(3))
        {
            // above and right are open
            grid[point.first][point.second] = 'L';
            toVisit.insert(std::pair<int, int>(point.first + 1, point.second));
            toVisit.insert(std::pair<int, int>(point.first, point.second - 1));
            return;
        }
        if (open.count(1) && open.count(2))
        {
            // left and below are open
            grid[point.first][point.second] = '7';
            toVisit.insert(std::pair<int, int>(point.first - 1, point.second));
            toVisit.insert(std::pair<int, int>(point.first, point.second + 1));
            return;
        }
        if (open.count(1) && open.count(3))
        {
            // left and right are open
            grid[point.first][point.second] = '-';
            toVisit.insert(std::pair<int, int>(point.first - 1, point.second));
            toVisit.insert(std::pair<int, int>(point.first + 1, point.second));
            return;
        }
        if (open.count(2) && open.count(3))
        {
            // below and right are open
            grid[point.first][point.second] = 'F';
            toVisit.insert(std::pair<int, int>(point.first - 1, point.second));
            toVisit.insert(std::pair<int, int>(point.first, point.second - 1));
            return;
        }
        return;
    }
}

void neighbors(std::pair<int, int> point, std::vector<std::vector<char>>& grid, std::set<int>& blocked, std::set<int>& open)
{   
   switch (grid[point.first - 1][point.second])
    {
        // above
        case '#':
        case 'L':
        case '-':
        case 'J':
            blocked.insert(0);
            break;
        case '.':
            break;
        default:
            open.insert(0);
            break;
    }
    switch (grid[point.first][point.second - 1])
    {
        // left
        case '#':
        case '7':
        case '|':
        case 'J':
            blocked.insert(1);
            break;
        case '.':
            break;
        default:
            open.insert(1);
            break;
    }
    switch (grid[point.first + 1][point.second])
    {
        // below
        case '#':
        case 'F':
        case '-':
        case '7':
            blocked.insert(2);
            break;
        case '.':
            break;
        default:
            open.insert(2);
            break;
    }
    switch (grid[point.first][point.second + 1])
    {
        // right
        case '#':
        case 'F':
        case '|':
        case 'L':
            blocked.insert(3);
            break;
        case '.':
            break;
        default:
            open.insert(3);
            break;
    }
}