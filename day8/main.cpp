#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <algorithm>
#include <functional>
#include <sstream>
#include <queue>
#include <stack>
#include <cmath>

using namespace std;

string reverseString (string s) {
    string output_string = "";
    stack<char> buffer;
    for (const char c : s)
        buffer.push(c);
    while (!buffer.empty()) {
        output_string += buffer.top();
        buffer.pop();
    }
    return output_string;
}

string seed = "hgvrmpqj";

char charAt(long long location) {
    if (location <= 8) {
        return seed[location - 1];
    }
    double n2 = sqrt(2 * location - (double)63 /4) - (double)1/2;
    // cout << "c" << n2 << endl;
    long long n = floor(n2);
    // cout << "d" << n << endl;
    if (n2 == (double)n)
        return charAt(n);
    // cout << "d" << n << endl;
    long long offset = location - n*(n+1) / 2 - 8;
    // cout << "e" << offset << endl;
    // cout << "f" << 2*(n+1) - offset << endl;
    return charAt(2*(n+1) - offset);  
}

int main() {
    // No parsing required. I will hardcode.
    // string seed = "hgvrmpqj";
    // for (size_t i = 0; i < 1000; i++)
    // {
    //     seed += reverseString(seed.substr(i,i + 1));
    //     // cout << seed << endl;
    //     if (seed.size() > (long long)(100000000000000LL + 1557LL + 16LL))
    //         break;
    // }

    // cout << seed.substr(1556,16);
    // int n = 7;
    // cout << sqrt(2*n - (float)39 / 4) - (float) 1 / 2;
    // cout << charAt(11);
    for (size_t i = (100000000000000LL + 1557LL); i < (100000000000000LL + 1557LL +16LL); i++)
    {
        cout << charAt(i);
    }
    
    // cout << seed;
}