#include <iostream>
#include <cmath>
#include <set>

#include "Debug.h"
#include "General.h"

const bool DEBUG = false;

// operations

void readInput(std::vector<char>& operation, std::vector<std::pair<int, int>>& parameters);
int operationResult(char op, int current, int a, int b);


int main() 
{
    std::vector<char> operation;
    std::vector<std::pair<int, int>> parameters;
    std::set<int> availableTime, fourDigits;

    fourDigits.insert(0);

    int a = 0, b, sum = 0;

    readInput(operation, parameters);
    printVector(operation, DEBUG, ",");
    printVector(parameters, DEBUG, ",");

    availableTime.insert(0);

    for (unsigned int i = 0; i < operation.size(); i++)
    {
        a = operationResult(operation[i], 0, parameters[i].first, parameters[i].second);
        availableTime.insert(a);
        for (unsigned int j = 0; j < operation.size(); j++)
        {
            b = operationResult(operation[j], a, parameters[j].first, parameters[j].second);
            availableTime.insert(b);
            for (unsigned int k = 0; k < operation.size(); k++)
            {
                availableTime.insert(operationResult(operation[k], b, parameters[k].first, parameters[k].second));
            }
        }
    }

    std::set<int>::iterator it;
    for (it = availableTime.begin(); it != availableTime.end(); ++it)
    {
        DebugStream(DEBUG) << *it << std::endl;
        sum += *it;
    }
    std::cout << "Part 1: " << sum << std::endl;

    sum = 0;
   
    while (!fourDigits.empty())
    {
        fourDigits.clear();
        for (it = availableTime.begin(); it != availableTime.end(); ++it)
        {
        for (unsigned int i = 0; i < operation.size(); i++)
        {
            DebugStream(DEBUG) << "Current available time: " << *it << std::endl;
            a = operationResult(operation[i], *it, parameters[i].first, parameters[i].second);
            if (a < 10000 && availableTime.find(a) == availableTime.end())
                fourDigits.insert(a);
        }
        }

        for (auto it = fourDigits.begin(); it != fourDigits.end(); ++it)
        {
            availableTime.insert(*it);
        }
    }
        for (it = availableTime.begin(); it != availableTime.end(); ++it)
    {
        DebugStream(DEBUG) << *it << std::endl;
        sum += *it;
    }
    std::cout << "Part 2: " << sum << std::endl;

    return 0;
}

void readInput(std::vector<char>& operation, std::vector<std::pair<int, int>>& parameters)
{
    int a = 0, b = 0;
    char c;
    while (cin >> c)
    {   
        switch (c)
        {
        case ' ':
        case ']':
        case '[':
            continue;
        case '*':
        case '/':
            operation.push_back(c);
            cin >> c;
            while (isdigit(c))
            {
                a = append(a, c - '0');
                cin >> c;
            }
            parameters.push_back({a, 0});
            a = 0;
            break;
        case 'b':
            a = 10;
            c = '/';
        case 'o':
            operation.push_back(c);
            parameters.push_back({a, b});
            for (unsigned int i = 0; i < 3; i++)
                cin >> c;
            break;

        default:
            while (isdigit(c))
            {
                a = append(a, c - '0');
                cin >> c;
            }
            switch (c)
            {
            case ']':
                operation.push_back('a');
                break;
            case '-':
                cin >> c;
                cin >> c;
                while (isdigit(c))
                {
                    b = append(b, c - '0');
                    cin >> c;
                }
                operation.push_back('s');
            }
            parameters.push_back({a, b});
        }
        a = 0;
        b = 0;
        
    }
}

int operationResult(char op, int current, int a, int b)
{
    string s;
    int octal = 0;
    int power = 0;
    switch (op)
    {
    case '*':
        return current * a;
    case '/':
        return current / a;
    case 'a':
        return append(current, a);
    case 's':
        s = to_string(current);
        for (unsigned int i = 0; i < s.size(); i++)
            if (s[i] == '0' + a)
                s[i] = '0' + b;
        return std::stoi(s);
    case 'o':
        while (current != 0)
        {
            octal += pow(10, power) * (current % 8);
            current /= 8;
            power++;
        }
        return octal;
    default:
        return current;
    }
}