#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <vector>
#include <algorithm>

using namespace std;

unordered_map<int, int> freq;
vector<pair<int,int>> freq_vec;

int main() {
    string filename = "input.txt";
    ifstream istrm(filename);

    if (!istrm.is_open())
        cout << "failed to open " << filename << '\n';
    else
    {
        int id;
        while (istrm >> id)
        {
            freq[id]++;
        }
        istrm.close();
    }

    vector<pair<int,int>> freq_vec(freq.begin(), freq.end());

    sort(freq_vec.begin(), freq_vec.end(), [](const auto &a, const auto &b){
        return a.second > b.second;
    });

    // 3 most common.
    long long out = 1;
    for (int i = 0; i <= 2; i++)
    {
        cout << freq_vec[i].first << ": " << freq_vec[i].second << '\n';
        out *= freq_vec[i].first;
    }
    cout << out << '\n';
    
    
    // 3 least common
    out = 1;
    for (int i = freq_vec.size() - 1; i >= freq_vec.size() - 3; i--)
    {
        cout << freq_vec[i].first << ": " << freq_vec[i].second << '\n';
        out *= freq_vec[i].first;
    }
    cout << out << '\n';
}