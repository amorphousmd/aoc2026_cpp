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

// [0->2] [bksp] [4] [oct] [1->9] [/2] [*8] [*5] [9]
// [0->2]
string button0 (string input_string) {
    string output_string = input_string;
    for (auto& c : output_string) {
        if (c == '0')
            c = '2';
    }
    return output_string;
}

// [bksp]
string button1 (string input_string) {
    int length = input_string.size();
    if (length <= 1)
        return "0";
    string output_string = input_string.substr(0, length - 1);
    
    return output_string;
}

// [4]
string button2 (string input_string) {
    if (input_string == "0")
        return "4";
    string output = input_string + "4";
    if (stoi(output) > 9999)
        return input_string;
    return output;
}

// [oct]
string button3 (string input_string) {
    int dec = stoi(input_string);
    std::stringstream ss;
    ss << std::oct << dec;
    if (stoi(ss.str()) > 9999)
        return input_string;
    return ss.str();
}

// [1->9]
string button4 (string input_string) {
    string output_string = input_string;
    for (auto& c : output_string) {
        if (c == '1')
            c = '9';
    }
    return output_string;
}

// [/2]
string button5 (string input_string) {
    int dec = stoi(input_string);
    dec /= 2;
    return to_string(dec);
}

// [*8]
string button6 (string input_string) {
    int dec = stoi(input_string);
    dec *= 8;
    if (dec > 9999)
        return input_string;
    return to_string(dec);
}

// [*5]
string button7 (string input_string) {
    int dec = stoi(input_string);
    dec *= 5;
    if (dec > 9999)
        return input_string;
    return to_string(dec);
}

// [9]
string button8 (string input_string) {
    if (input_string == "0")
        return "9";
    string output = input_string + "9";
    if (stoi(output) > 9999)
        return input_string;
    return output;
}

vector<function<string(string)>> function_list = 
{
    button0, 
    button1,
    button2,
    button3,
    button4,
    button5,
    button6,
    button7,
    button8
};

int main() {
    // I'm brute forcing everything and not going to write any parser.
    // At most 3 buttons so 1, 2 ,3. I will brute every cases in here
    // 0 returns 0
    unordered_set<int> unique_results;
    // 1
    for (size_t i = 0; i < function_list.size(); i++)
    {
        unique_results.insert(stoi(function_list[i]("0")));
    }

    // 2
    for (size_t i = 0; i < function_list.size(); i++)
    {
        for (size_t j = 0; j < function_list.size(); j++)
        {
            string first_press_result = function_list[i]("0");
            unique_results.insert(stoi(function_list[j](first_press_result)));
        }
    }

    // 3
    for (size_t i = 0; i < function_list.size(); i++)
    {
        for (size_t j = 0; j < function_list.size(); j++)
        {
            for (size_t k = 0; k < function_list.size(); k++)
            {
                string first_press_result = function_list[i]("0");
                string second_press_result = function_list[j](first_press_result);
                unique_results.insert(stoi(function_list[k](second_press_result)));
            }
        }
    }
    
    int sum = 0;
    for (auto x : unique_results)
        sum += x;

    cout << sum << endl;

    unordered_set<int> unique_results_part2;
    // Second part. Check all 10000 cases and what happens after a button is pressed
    queue<int> q;
    q.push(0);
    while (!q.empty())
    {
        int front = q.front();
        q.pop();
        for (size_t i = 0; i < function_list.size(); i++)
        {
            int result_after_press = stoi(function_list[i](to_string(front)));
            if (unique_results_part2.count(result_after_press) == 0) { // Not found. Push queue
                unique_results_part2.insert(result_after_press);
                q.push(result_after_press);
            }

        }
        
    }
    
    sum = 0;
    for (auto x : unique_results_part2)
    {
        sum += x;
    }
    
    cout << sum;
}