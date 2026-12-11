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

using namespace std;

// Will use a hash map like this to do linkage between lights. 
unordered_map<int, unordered_set<int>> map;

// Crappy hand rolled parse
void parse(string& s) {
    // Asuming format is [num1]-[num2],[num3],....
    int start = 0;
    int end = 0;
    // Grabbing the first number;
    for (size_t i = 0; i < s.size(); i++)
    {
        if (s[i] == '-')
        {
            end = i;
            break;
        }
    }
    int first_num = stoi(s.substr(0, end));
    // Move both to the first char right of the '-'
    end++;
    start = end;
    vector<int> right_side = {};
    for (size_t i = start; i < s.size(); i++)
    {
        if (s[i] == ',')
        {
            end = i;
            right_side.push_back(stoi(s.substr(start, end - start)));
            start = i + 1;
        }
        end++;
    }
    right_side.push_back(stoi(s.substr(start, end - start))); // last num.
    // cout << first_num << " - ";
    // for (auto x : right_side)
    //     cout << x << " ";
    // cout << "\n";
    for (int num : right_side)
        map[num].insert(first_num);
    for (int num : right_side)
        map[first_num].insert(num);
}

bool contains(const std::vector<int>& v, int target) {
    return std::find(v.begin(), v.end(), target) != v.end();
}

int main() {
    string filename = "input.txt";
    ifstream istrm(filename);

    if (!istrm.is_open())
        cout << "failed to open " << filename << '\n';
    else
    {
        string row;
        while (istrm >> row)
        {
            parse(row);   
        }
        // We found the 4 corner here. The ones where the x.second.size() is 2.
        vector<int> four_corners;
        vector<vector<int>> four_corners_children_at_depth_20 = {};
        four_corners_children_at_depth_20.resize(4);

        for (auto& x : map)
            if (x.second.size() == 2)
                four_corners.push_back(x.first);
        
        // N = 41 -> So we do BFS to depth of 20 in all 4 corners.
        // We then find what ever number is inside all 4 of those lists.
        for (size_t corner_index = 0; corner_index < 4; corner_index++)
        {
            int depth = 0;
            queue<int> q = {};
            q.push(four_corners[corner_index]);
            unordered_set<int> marked = {};
            marked.insert(four_corners[corner_index]);
            while (1)
            {
                // Have to do this stupid crap to establish depth in BFS.
                vector<int> current_queue;
                while (!q.empty())
                {
                    int front = q.front();
                    q.pop();
                    current_queue.push_back(front);
                }
                
                for (const int& num : current_queue) {
                    for (int child : map[num]) {
                        if (!marked.count(child)) {
                            q.push(child);
                            marked.insert(child);
                        }
                    }
                }
                
                depth++;
                int number_to_find = 2026;
                if (depth == 81 || contains(current_queue, number_to_find)) // we start at 1 so depth 41.
                {
                    four_corners_children_at_depth_20[corner_index].push_back(depth);
                    break;
                }
            }   
        }

        for (size_t corner_index = 0; corner_index < 4; corner_index++)
        {
            cout << corner_index << ": ";
            for (auto x : four_corners_children_at_depth_20[corner_index])
                cout << x << " ";
            cout << endl;
        }

        // Find numbers in all 4 lists. Because I don't know what edge is next to the other.
        vector<int> result = {};
        for (const auto& x : four_corners_children_at_depth_20[0]) {
            if (contains(four_corners_children_at_depth_20[1], x) && 
                contains(four_corners_children_at_depth_20[2], x) &&
                contains(four_corners_children_at_depth_20[3], x)) 
            {
                result.push_back(x);
            }
        }
        
        for (auto x : result)
            cout << x << " ";
    }
}