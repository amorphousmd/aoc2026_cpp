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

struct Ruleline {
    vector<pair<string,int>> lhs;
    pair<int,int> rhs;
};

vector<Ruleline> rules = {};
unordered_set<string> unique_variables;

int getIndex(string target) {
    auto it = unique_variables.find(target);

    if (it == unique_variables.end()) {
        return -1;
    }

    return distance(unique_variables.begin(), it);
}

pair<int,int> convertStringToXyPair(string s) {
    size_t comma_location = s.find(",");
    return {stoi(s.substr(0,comma_location)),
            stoi(s.substr(comma_location + 1, s.size() - comma_location))};
}

long long acc = 412;

void parse (const string& input_string) {
    if (input_string.find(" + ") != std::string::npos) {
        if (input_string.find(" > ") != std::string::npos) {
            size_t operand_location = input_string.find(" > ") + 3;
            long long compare_with = stoll(input_string.substr(operand_location, input_string.size() - operand_location));
            if (acc <= compare_with)
                return;
        } else if (input_string.find(" < ") != std::string::npos) {
            size_t operand_location = input_string.find(" < ") + 3;
            long long compare_with = stoll(input_string.substr(operand_location, input_string.size() - operand_location));
            if (acc >= compare_with)
                return;
        }
        size_t end_location = input_string.size();
        if (input_string.find(" if ") != std::string::npos) {
            end_location = input_string.find(" if ");
        }
        size_t start_location = input_string.find(" + ") + 3;
        // cout << start_location << endl;
        // cout << end_location << endl;
        long long addition = stoll(input_string.substr(start_location, end_location - start_location));
        // cout << input_string.substr(start_location, end_location - start_location);
        // cout << addition;
        acc += addition;
    } else if (input_string.find(" - ") != std::string::npos) {
        if (input_string.find(" > ") != std::string::npos) {
            size_t operand_location = input_string.find(" > ") + 3;
            long long compare_with = stoll(input_string.substr(operand_location, input_string.size() - operand_location));
            if (acc <= compare_with)
                return;
        } else if (input_string.find(" < ") != std::string::npos) {
            size_t operand_location = input_string.find(" < ") + 3;
            long long compare_with = stoll(input_string.substr(operand_location, input_string.size() - operand_location));
            if (acc >= compare_with)
                return;
        }
        size_t start_location = input_string.find(" = ") + 3;
        size_t end_location = input_string.find(" - ");
        long long subtractor = stoll(input_string.substr(start_location, end_location - start_location));
        // cout << subtractor << endl;
        acc = subtractor - acc;
    } else {
        // This shouldn't happen.
        cout << "?" << "\n";
    }
}

vector<string> instructions;

// Toy reasoning.
// If (x > K) action()
// then suppose the action is taken, then x is > K.
// Otherword, reverse(X) > K
// or we don't reverse. The result must be <= K.
// If any of these 2 fails the check. The the proginator is invalid. 

// Find parents at line N
unordered_set<long long> possible_proginator;
void reverseParse(long long result, int line) {
    if (line < 0) {
        possible_proginator.insert(result);
        return;
    }
    string input_string = instructions[line];
    if (input_string.find(" if ") == std::string::npos) // No if statement. Direct reverse and pass up.
    { 
        if (input_string.find(" + ") != std::string::npos) 
        {
            size_t end_location = input_string.size();
            size_t start_location = input_string.find(" + ") + 3;
            long long addition = stoll(input_string.substr(start_location, end_location - start_location));
            result -= addition;
            reverseParse(result, line - 1);
        } 
        else if (input_string.find(" - ") != std::string::npos) 
        {
            size_t start_location = input_string.find(" = ") + 3;
            size_t end_location = input_string.find(" - ");
            long long subtractor = stoll(input_string.substr(start_location, end_location - start_location));
            result = subtractor - result;
            reverseParse(result, line - 1);
        }
    } 
    else 
    { // There's an if statement. So must check the condition satisfy before passing up.
        if (input_string.find(" + ") != std::string::npos) 
        {
            size_t end_location = input_string.find(" if ");
            size_t start_location = input_string.find(" + ") + 3;
            long long addition = stoll(input_string.substr(start_location, end_location - start_location));
            if (input_string.find(" > ") != std::string::npos) 
            {
                size_t operand_location = input_string.find(" > ") + 3;
                long long compare_with = stoll(input_string.substr(operand_location, input_string.size() - operand_location));
                if (result <= compare_with) {
                    reverseParse(result, line - 1);
                }
                result -= addition;
                if (result > compare_with) {
                    reverseParse(result, line - 1);
                }
            } 
            else if (input_string.find(" < ") != std::string::npos) 
            {
                size_t operand_location = input_string.find(" < ") + 3;
                long long compare_with = stoll(input_string.substr(operand_location, input_string.size() - operand_location));
                if (result >= compare_with) {
                    reverseParse(result, line - 1);
                }
                result -= addition;
                if (result < compare_with) {
                    reverseParse(result, line - 1);
                }
            }
        } 
        else if (input_string.find(" - ") != std::string::npos) 
        {
            size_t start_location = input_string.find(" = ") + 3;
            size_t end_location = input_string.find(" - ");
            long long subtractor = stoll(input_string.substr(start_location, end_location - start_location));
            if (input_string.find(" > ") != std::string::npos) 
            {
                size_t operand_location = input_string.find(" > ") + 3;
                long long compare_with = stoll(input_string.substr(operand_location, input_string.size() - operand_location));
                if (result <= compare_with) {
                    reverseParse(result, line - 1);
                }
                result = subtractor - result;
                if (result > compare_with) {
                    reverseParse(result, line - 1);
                }
            } 
            else if (input_string.find(" < ") != std::string::npos) 
            {
                size_t operand_location = input_string.find(" < ") + 3;
                long long compare_with = stoll(input_string.substr(operand_location, input_string.size() - operand_location));
                if (result >= compare_with) {
                    reverseParse(result, line - 1);
                }
                result = subtractor - result;
                if (result < compare_with) {
                    reverseParse(result, line - 1);
                }
            }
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
            // parse(row);
            instructions.push_back(row);
        }
    }

    size_t instruction_size = instructions.size();
    reverseParse(2026, instruction_size - 1);
    // for (auto x : possible_proginator)
    //     cout << x << endl;
    cout << "count: " << possible_proginator.size() << endl;

    // cout << acc;
}