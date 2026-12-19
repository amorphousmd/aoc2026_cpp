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

struct Interval {
    long long start;
    long long end;
};

// We are going to walk backwards. For each line which intervals could have generated this.
vector<Interval> interval_list = {
};

int mergeIntervals (Interval left_interval, Interval right_interval, Interval& return_interval) {
    // for (auto x : interval_list)
    // {
    //     cout << x.sta
    // }
    if (left_interval.end + 1 >= right_interval.start) {
        long long lower_start;
        if (left_interval.start < right_interval.start)
            lower_start = left_interval.start;
        else
            lower_start = right_interval.start;

        long long higher_end;
        if (left_interval.end > right_interval.end)
            higher_end = left_interval.end;
        else
            higher_end = right_interval.end;
        return_interval.start = lower_start;
        return_interval.end = higher_end;

        return 0;
    }
    return -1;
}

// Runs when there's an if i < K
int lessClip(Interval& input_interval, long long upper_clip) {
    if (input_interval.start >= upper_clip)
        return -1;
    if (input_interval.end < upper_clip)
        return 0;
    // If we gets here then we got input.start < upper_clip <= input.end
    input_interval.end = upper_clip - 1;
    return 0;
}

// Runs when there's an if i <= K
int lessEqualClip(Interval& input_interval, long long upper_clip) {
    if (input_interval.start > upper_clip)
        return -1;
    if (input_interval.end <= upper_clip)
        return 0;
    // If we gets here then we got input.start <= upper_clip < input.end
    input_interval.end = upper_clip;
    return 0;
}

// Runs when there's an if i > K
int moreClip(Interval& input_interval, long long lower_clip) {
    if (input_interval.end <= lower_clip)
    return -1;
    if (input_interval.start > lower_clip)
    return 0;
    // If we gets here then we got input.start <= lower_clip < input.end
    input_interval.start = lower_clip + 1;
    return 0;
}

// Runs when there's an if i >= K
int moreEqualClip(Interval& input_interval, long long lower_clip) {
    if (input_interval.end < lower_clip)
        return -1;
    if (input_interval.start >= lower_clip)
        return 0;
    // If we gets here then we got input.start < lower_clip <= input.end
    input_interval.start = lower_clip;
    return 0;
}

void mergeIntervalList() {
    for (size_t i = 0; i < interval_list.size() - 1; i++)
    {
        // cout << "cs" << i;
        Interval left = interval_list[i];
        Interval right = interval_list[i + 1];
        Interval return_interval;
        if (mergeIntervals(left, right, return_interval) != -1)
        {
            // If merge is successfal, we must decrease the index;
            interval_list[i] = return_interval;
            interval_list.erase(interval_list.begin() + i + 1);
            i--;
        } // Else it's good and we just increase the index.
    }
}

vector<string> instructions;

void parse(const string& input_string) {
    if (input_string.find(" + ") != std::string::npos) 
    {
        vector<Interval> temp_interval_list = {};
        size_t end_location = input_string.size();
        if (input_string.find(" if ") != std::string::npos) 
        {
            end_location = input_string.find(" if ");
        }
        size_t start_location = input_string.find(" + ") + 3;
        long long addition = stoll(input_string.substr(start_location, end_location - start_location));

        if (input_string.find(" > ") != std::string::npos) 
        {
            size_t operand_location = input_string.find(" > ") + 3;
            long long compare_with = stoll(input_string.substr(operand_location, input_string.size() - operand_location));
            for (auto x : interval_list)
            {
                // We either take the > path
                Interval taken_path_interval = x;
                taken_path_interval.start -= addition;
                taken_path_interval.end -= addition;

                if (-1 != moreClip(taken_path_interval, compare_with))
                {
                    temp_interval_list.push_back(taken_path_interval);
                }

                // Or we don't take that path
                Interval not_taken_path_interval = x;
                if (-1 != lessEqualClip(not_taken_path_interval, compare_with))
                {
                    temp_interval_list.push_back(not_taken_path_interval);
                }
            }
            
            sort(temp_interval_list.begin(), temp_interval_list.end(), [](const auto& a, const auto& b) {
                return a.start <= b.start; // Use '>' for descending
            });

            interval_list = temp_interval_list;
            mergeIntervalList();
            return;
        } 
        else if (input_string.find(" < ") != std::string::npos) 
        {
            size_t operand_location = input_string.find(" < ") + 3;
            long long compare_with = stoll(input_string.substr(operand_location, input_string.size() - operand_location));
            for (auto x : interval_list)
            {
                // We either take the < path
                Interval taken_path_interval = x;
                taken_path_interval.start -= addition;
                taken_path_interval.end -= addition;

                if (-1 != lessClip(taken_path_interval, compare_with))
                {
                    temp_interval_list.push_back(taken_path_interval);
                }

                // Or we don't take that path
                Interval not_taken_path_interval = x;
                if (-1 != moreEqualClip(not_taken_path_interval, compare_with))
                {
                    temp_interval_list.push_back(not_taken_path_interval);
                }
            }

            sort(temp_interval_list.begin(), temp_interval_list.end(), [](const auto& a, const auto& b) {
                return a.start <= b.start; // Use '>' for descending
            });


            interval_list = temp_interval_list;
            mergeIntervalList();
            return;
        }

        // Base case. No if, we just mutate every element in the interval.
        for (Interval& x : interval_list) 
        {
            x.start -= addition;
            x.end -= addition;
        }
    } 
    else if (input_string.find(" - ") != std::string::npos) 
    {
        vector<Interval> temp_interval_list = {};
        size_t start_location = input_string.find(" = ") + 3;
        size_t end_location = input_string.find(" - ");
        long long subtractor = stoll(input_string.substr(start_location, end_location - start_location));

        if (input_string.find(" > ") != std::string::npos) 
        {
            size_t operand_location = input_string.find(" > ") + 3;
            long long compare_with = stoll(input_string.substr(operand_location, input_string.size() - operand_location));

            for (auto x : interval_list)
            {
                // We either take the > path
                Interval taken_path_interval = x;
                taken_path_interval.start = subtractor - taken_path_interval.start;
                taken_path_interval.end = subtractor - taken_path_interval.end;
                long long temp = taken_path_interval.end;
                taken_path_interval.end = taken_path_interval.start;
                taken_path_interval.start = temp; // Swap to keep the left smaller than right.

                if (-1 != moreClip(taken_path_interval, compare_with))
                {
                    temp_interval_list.push_back(taken_path_interval);
                }

                // Or we don't take that path
                Interval not_taken_path_interval = x;
                if (-1 != lessEqualClip(not_taken_path_interval, compare_with))
                {
                    temp_interval_list.push_back(not_taken_path_interval);
                }
            }

            sort(temp_interval_list.begin(), temp_interval_list.end(), [](const auto& a, const auto& b) {
                return a.start <= b.start; // Use '>' for descending
            });

            interval_list = temp_interval_list;
            mergeIntervalList();
            return;
        } 
        else if (input_string.find(" < ") != std::string::npos) 
        {
            size_t operand_location = input_string.find(" < ") + 3;
            long long compare_with = stoll(input_string.substr(operand_location, input_string.size() - operand_location));
            
            for (auto x : interval_list)
            {
                // We either take the < path
                Interval taken_path_interval = x;
                taken_path_interval.start = subtractor - taken_path_interval.start;
                taken_path_interval.end = subtractor - taken_path_interval.end;
                long long temp = taken_path_interval.end;
                taken_path_interval.end = taken_path_interval.start;
                taken_path_interval.start = temp; // Swap to keep the left smaller than right.

                if (-1 != lessClip(taken_path_interval, compare_with))
                {
                    temp_interval_list.push_back(taken_path_interval);
                }

                // Or we don't take that path
                Interval not_taken_path_interval = x;
                if (-1 != moreEqualClip(not_taken_path_interval, compare_with))
                {
                    temp_interval_list.push_back(not_taken_path_interval);
                }
            }

            sort(temp_interval_list.begin(), temp_interval_list.end(), [](const auto& a, const auto& b) {
                return a.start <= b.start; // Use '>' for descending
            });

            interval_list = temp_interval_list;
            mergeIntervalList();
            return;
        }
        
        // Base case. No if, we just mutate every element in the interval.
        for (Interval& x : interval_list) 
        {
            x.start = subtractor - x.start;
            x.end = subtractor - x.end;
            long long temp = x.end;
            x.end = x.start;
            x.start = temp; // Swap to keep the left smaller than right.
        }
    }
}

int main() {
    string filename = "input.txt";
    ifstream istrm(filename);
    if (!istrm.is_open())
        cout << "failed to open " << filename << '\n';
    else
    {
        string row;
        while (getline(istrm, row))
        {
            instructions.push_back(row);
        }
    }
    
    interval_list = {{2026, 2026}};
    for (int i = instructions.size() - 1; i >= 0; i--)
    {
        parse(instructions[i]);
    }

    long long count = 0;
    for (auto x : interval_list)
    {
        count += (x.end - x.start + 1LL);
    }
    
    cout << count;
}