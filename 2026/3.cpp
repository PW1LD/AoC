#include <vector>
#include <algorithm>

#include "General.h"
#include "Debug.h"

const bool DEBUG = false;

int main() 
{
    vector<vector<char>> map = readCharMatrix(DEBUG);

    unsigned mapWidth = map[0].size();
    unsigned mapHeight = map.size();
    int squareCount = 0;
    int scewedSquareCount = 0;

    for (unsigned y = 0; y < mapHeight; ++y) 
    {
        for (unsigned x = 0; x < mapWidth; ++x) 
        {
            if (map[y][x] == '#') 
            {
                for (unsigned yy = y + 1; yy < mapHeight; ++yy)
                {
                    for (unsigned xx = 0; xx < x + 1; ++xx)
                    {
                        if (map[yy][xx] == '#')
                        {
                            if (x + yy - y < mapWidth && yy + x - xx < mapHeight && map[y + x - xx][x + yy - y] == '#' && map[yy + x - xx][xx + yy - y] == '#')
                            {
                                DebugStream(DEBUG) << "Square found at: (" << y << "," << x << "), (" << y + x - xx << "," << x + yy - y << ")";
                                DebugStream(DEBUG) << ", (" << yy << "," << xx << "), (" << yy + x - xx << "," << xx + yy - y << ")" << endl;
                                if (x == xx)
                                {
                                    ++squareCount;
                                }
                                else
                                {
                                    ++scewedSquareCount;
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    cout << "Part 1: " << squareCount << endl;
    cout << "Part 2: " << scewedSquareCount + squareCount << endl;


    return 0;
}