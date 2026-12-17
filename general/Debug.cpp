#include "Debug.h"

using namespace std;

void printMap(const map<int, vector<int>>& m, bool debug) {
    if (!debug) return;
    for (const auto& [key, values] : m) {
        cout << key << ": ";
        printVector(values, debug);
		cout << "\033[1A\r";
    }
	cout << endl;
}

void printSet(const set<int>& s, bool debug) {
    if (!debug) return;
    for (const auto& value : s) {
        cout << value << " ";
    }
    cout << endl;
}

void printMatrix(vector<vector<char>> matrix, bool debug, string delimeter)
{
	if (debug)
	{
		for (auto itRow = matrix.begin(); itRow != matrix.end(); ++itRow)
		{
			for (auto itCol = (*itRow).begin(); itCol != (*itRow).end(); ++itCol)
			{
				cout << *itCol << delimeter;
			}
			if (delimeter.size())
			{
				cout << "\b \b";
			}
			cout << endl;
		}
		cout << endl;
	}
}

void printMatrix(vector<vector<int>> matrix, bool debug, string delimeter)
{
	if (debug)
	{
		for (auto itRow = matrix.begin(); itRow != matrix.end(); ++itRow)
		{
			for (auto itCol = (*itRow).begin(); itCol != (*itRow).end(); ++itCol)
			{
				cout << *itCol << delimeter;
			}
			if (delimeter.size())
			{
				cout << "\b \b";
			}
			cout << endl;
		}
		cout << endl;
	}
}

void printVector(vector<char> vec, bool debug, string delimeter)
{
	if (debug)
	{
		for (auto it = vec.begin(); it != vec.end(); ++it)
		{
			cout << *it << delimeter;
		}
		if (delimeter.size())
		{
			cout << "\b \b";
		}
		cout << endl << endl;
	}
}

void printVector(vector<int> vec, bool debug, string delimeter)
{
	if (debug)
	{
		for (auto it = vec.begin(); it != vec.end(); ++it)
		{
			cout << *it << delimeter;
		}
		if (delimeter.size())
		{
			cout << "\b \b";
		}
		cout << endl << endl;
	}
}

void printVector(vector<pair<int, int>> vec, bool debug, string delimeter)
{
	if (debug)
	{
		for (auto it = vec.begin(); it != vec.end(); ++it)
		{
			cout << "(" << it->first << ", " << it->second << ")" << delimeter;
		}
		if (delimeter.size())
		{
			cout << "\b \b";
		}
		cout << endl << endl;
	}
}

void printVector(vector<string> vec, bool debug, string delimeter)
{
	if (debug)
	{
		for (auto it = vec.begin(); it != vec.end(); ++it)
		{
			cout << *it << delimeter;
		}
		if (delimeter.size())
		{
			cout << "\b \b";
		}
		cout << endl << endl;
	}
}