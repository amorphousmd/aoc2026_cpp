#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <algorithm>

using namespace std;


bool canFitInCurrentWindowSize(string& input_string, int window_size) {
    // If window size is S, then in order for char c to sit in position x.
    // c % S must be a place that is not taken by another character 
    unordered_map<int, char> slots;
    for (size_t i = 0; i < input_string.size(); i++) {
        if (input_string[i] != '?') {
            if (slots.count(i % window_size) == 0) {
                slots[i % window_size] = input_string[i];
            } else {
                if (slots[i % window_size] != input_string[i])
                    return false;
            }
        }
    }
    return true;
}

int findMinReplication(string& input_string) {
    unordered_set<char> unique_chars;
    for (const auto& s : input_string) {
        if (s != '?')
        {
            unique_chars.insert(s);
        }
    }
    size_t lower_bound = unique_chars.size();
    if (unique_chars.size() <= 1)
        return 1;
    
    for (size_t window_size = lower_bound; window_size < input_string.size(); window_size++)
    {
        if (canFitInCurrentWindowSize(input_string, window_size))
            return window_size;
    }

    return input_string.size();
}

int main() {
    string filename = "input.txt";
    ifstream istrm(filename);
    int count = 0;

    if (!istrm.is_open())
        cout << "failed to open " << filename << '\n';
    else
    {
        string row_line;
        // while (istrm >> row_line)
        // {
        //     count+= findMinReplication(row_line);
        // }

        string total_string;
        while (istrm >> row_line)
        {
            total_string += row_line;
        }
        count+= findMinReplication(total_string);

        istrm.close();
    }

    cout << count;
}