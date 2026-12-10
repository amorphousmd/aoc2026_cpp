#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <vector>
#include <algorithm>

using namespace std;

unordered_map<char, int> map = 
{
    {'r', 1}, 
    {'o', 2}, 
    {'y', 3}, 
    {'g', 4}, 
    {'b', 5}, 
    {'v', 6},
};

unordered_map<char, int> freq = 
{
    {'r', 0}, 
    {'o', 0}, 
    {'y', 0}, 
    {'g', 0}, 
    {'b', 0}, 
    {'v', 0},
};

int main() {
    string filename = "input.txt";
    string program;
    ifstream istrm(filename);

    if (!istrm.is_open())
        cout << "failed to open " << filename << '\n';
    else
    {
        while (istrm >> program)
        {
            ;
        }
        istrm.close();
    }

    int ante = 0;
    char curr = 'r';
    int pos = 0;

    // Problem 1
    for (const char c : program) {        
        if (map[c] <= map[curr])
            ante++; 
        pos = ante * 6 + map[c];
        curr = c;
    }

    cout << pos - 1 << endl;

    // Problem 2
    for (const char c : program) {        
        freq[c]++;
    }

    int sum = 0;
    for (const auto x : freq)
        sum += x.second * 6;
        // cout << x.first << " " << x.second << "\n";
    sum = sum - 1 - 2 - 1 - 1;
    cout << sum;
}