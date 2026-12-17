#include "General.h"

vector<vector<char>> readCharMatrix(bool debug)
{
	string line;
	vector<vector<char>> matrix;

	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);

	while (getline(cin, line))
	{
		matrix.push_back(vector<char>(line.begin(), line.end()));
	}
	printMatrix(matrix, debug);

	return matrix;
}

vector<vector<int>> readCharToIntMatrix(std::map<char, int> charToIntMap, bool debug)
{
	string line;
	vector<vector<int>> matrix;

	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);

	while (getline(cin, line))
	{
		vector<int> row;
		for (char c : line)
		{
			row.push_back(charToIntMap[c]);
		}
		matrix.push_back(row);
	}
	printMatrix(matrix, debug);

	return matrix;
}

vector<int> readIntVector(bool debug)
{
	string line;
	vector<int> vec;

	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);

	while (getline(cin, line))
	{
		vec.push_back(stoi(line));
	}

	printVector(vec, debug);

	return vec;

}

int append(int current, int value)
{
    if (current == 0)
        return value;

    return std::stoi(std::to_string(current) + std::to_string(value));
}

std::vector<std::string> split(const std::string& str, char delimiter)
{
    std::vector<std::string> tokens;
    std::string token;
    std::istringstream tokenStream(str);
    while (std::getline(tokenStream, token, delimiter))
    {
        tokens.push_back(token);
    }
    return tokens;
}

long long artithmeticSum(long long start, long long stop, long long increment, bool debug)
{
	long long sum, n;

	if (start > stop)
	{
		DebugStream(debug) << "increment " << increment << ": " << start << " < " << stop << " => 0" << endl << endl;
		return 0;
	}

	if (start == stop)
	{
		DebugStream(debug) << "increment " << increment << ": " << start << " == " << stop << " => " << start  << endl << endl;
		return start;
	}


	n = (stop - start) / increment + 1;

	sum = (start + stop) * n / 2;

	DebugStream(debug) << "increment " << increment << ": (" << start << " + " << stop << ")" << " * " << n << " / 2 = " << sum << endl << endl;

	return sum;
}

