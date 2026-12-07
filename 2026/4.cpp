#include <vector>

#include "General.h"
#include "Debug.h"

const bool DEBUG = false;

const std::map<char, int> COLOURS = {
    {'?', 0},
    {'r', 1},
    {'o', 2},
    {'y', 3},
    {'g', 4},
    {'b', 5},
    {'v', 6},
};

int main()
{
    vector<vector<int>> barcodes = readCharToIntMatrix(COLOURS, DEBUG);

    int totalCount = 0;

    for (const auto &row : barcodes)
    {
        bool smallestFound = false;
        int mod = 1;
        while (!smallestFound)
        {
            smallestFound = true;
            std::vector<int> mods(mod, 0);
            for (unsigned i = 0; i < row.size(); i++)
            {
                if (row[i] == 0)
                    continue;

                if (mods[i%mod] != 0 && mods[i%mod] != row[i])
                {
                    smallestFound = false;
                    mod++;
                    break;
                }
                mods[i%mod] = row[i];
            }
        }
        DebugStream(DEBUG) << "Smallest mod for this row: " << mod << std::endl;
        totalCount += mod;
    }

    std::cout << "Part 1: " << totalCount << std::endl;

    bool smallestFound = false;
    int mod = 1;
    while (!smallestFound)
    {
        int rowIndex = 0;
        smallestFound = true;
        std::vector<int> mods(mod, 0);
        DebugStream(DEBUG) << "Trying mod: " << mod << std::endl;
        for (const auto &row : barcodes)
        {
            for (unsigned i = 0; i < row.size(); i++)
            {
                if (row[i] == 0)
                    continue;

                if (mods[(i + rowIndex) % mod] != 0 && mods[(i + rowIndex) % mod] != row[i])
                {
                    smallestFound = false;
                    mod++;
                    break;
                }
                mods[(i + rowIndex) % mod] = row[i];
            }
            rowIndex += row.size();
            if (!smallestFound)
                break;
        }
    }
    std::cout << "Part 2: " << mod << std::endl;

    return 0;
}