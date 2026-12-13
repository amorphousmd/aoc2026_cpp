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

string filename = "input.txt";
ifstream istrm(filename);
unordered_map<string, vector<string>> map;

pair<int,int> convertStringToXyPair(string s) {
    size_t comma_location = s.find(",");
    return {stoi(s.substr(0,comma_location)),
            stoi(s.substr(comma_location + 1, s.size() - comma_location))};
}

void parse (const string& input_string) {
    if (input_string.find(" is at") != std::string::npos) {
        size_t operator_location = input_string.find(" is at");
        string variable = input_string.substr(0, operator_location);
        vector<string> operations = {};
        operations.push_back("AT"); // Operator

        size_t start_operand = operator_location + 7;
        size_t operand_length = input_string.size() - start_operand; 
        operations.push_back(input_string.substr(start_operand, operand_length));

        map[variable] = operations;
    } else if (input_string.find(" is between") != std::string::npos) {
        size_t operator_location = input_string.find(" is between");
        string variable = input_string.substr(0, operator_location);
        vector<string> operations = {};
        operations.push_back("BETWEEN"); // Operator

        size_t and_locatiton =  input_string.find(" and");
        size_t start_operand1 = operator_location + 12;
        size_t operand1_length = and_locatiton - start_operand1;
        string operand1 = input_string.substr(start_operand1, operand1_length);
        operations.push_back(operand1);

        size_t start_operand2 = and_locatiton + 5;
        size_t operand2_length = input_string.size() - start_operand2;
        string operand2 = input_string.substr(start_operand2, operand2_length);
        operations.push_back(operand2);

        map[variable] = operations;
        // // We need to have 3 rules here;
        // // 1. var = op2 + op1 / 2
        // // 2. op2 = var * 2 - op1
        // // 3. op1 = var * 2 - op2
        // operations = {};
        // operations.push_back("SIDE");
        // operations.push_back(variable);
        // operations.push_back(operand2);
        // map[operand1] = operations;

        // operations = {};
        // operations.push_back("SIDE");
        // operations.push_back(variable);
        // operations.push_back(operand1);
        // map[operand2] = operations;
    } else if (input_string.find(" from") != std::string::npos) {
        size_t operator_location = input_string.find(" is ");
        string variable = input_string.substr(0, operator_location);
        vector<string> operations = {};
        operations.push_back("SHIFT"); // Operator

        size_t from_locatiton =  input_string.find(" from");
        size_t start_operand1 = operator_location + 4;
        size_t operand1_length = from_locatiton - start_operand1;
        string operand1 = input_string.substr(start_operand1, operand1_length);
        operations.push_back(operand1);

        size_t start_operand2 = from_locatiton + 6;
        size_t operand2_length = input_string.size() - start_operand2;
        string operand2 = input_string.substr(start_operand2, operand2_length);
        operations.push_back(operand2);
        map[variable] = operations;

        // Need to handle another case here. X is Z from Y means Y is -Z from X;
        // However only handle if there isn't already a MID operation.
        // pair<int, int> xyshift = convertStringToXyPair(operand1);
        // string invertedXy = "";
        // invertedXy += to_string(-xyshift.first);
        // invertedXy += ",";
        // invertedXy += to_string(-xyshift.second);
        // operations = {};
        // operations.push_back("SHIFT");
        // operations.push_back(invertedXy);
        // operations.push_back(variable);
        // if (!map.contains(operand2))
        //     map[operand2] = operations;
    } else {
        // This shouldn't happen.
        cout << "?" << "\n";
    }
}

// Another round to add rules for not yet without rules.
void parse2ndTime (const string& input_string) {
    
}


// Assuming both are strings of "X,Y"
string shiftFrom(string shift, string from) {
    pair<int,int> xypair_shift = convertStringToXyPair(shift);
    pair<int,int> xypair_from = convertStringToXyPair(from);
    int output_first = xypair_shift.first + xypair_from.first;
    int output_second = xypair_shift.second + xypair_from.second;
    string output_string = "";
    output_string += to_string(output_first);
    output_string += ",";
    output_string += to_string(output_second);
    return output_string;
}

string middleOf(string pos1, string pos2) {
    pair<int,int> xypair_pos1 = convertStringToXyPair(pos1);
    pair<int,int> xypair_pos2 = convertStringToXyPair(pos2);
    int output_first = (xypair_pos1.first + xypair_pos2.first) / 2;
    int output_second = (xypair_pos1.second + xypair_pos2.second) / 2;
    string output_string = "";
    output_string += to_string(output_first);
    output_string += ",";
    output_string += to_string(output_second);
    return output_string;
}

string getSide(string pos1, string pos2) {
    pair<int,int> xypair_pos1 = convertStringToXyPair(pos1);
    pair<int,int> xypair_pos2 = convertStringToXyPair(pos2);
    int output_first = (xypair_pos1.first * 2 - xypair_pos2.first);
    int output_second = (xypair_pos1.second * 2 - xypair_pos2.second);
    string output_string = "";
    output_string += to_string(output_first);
    output_string += ",";
    output_string += to_string(output_second);
    return output_string;
}

string find(string variable, string parent);

string findAnotherWay(string variable, string parent) {
    // Find another rule. Middle -> Side and Shift -> Reverse shift;
    cout << "Finding" << endl;
    istrm.open("input.txt");
    if (!istrm.is_open())
        cout << "failed to open " << filename << '\n';
    else
    {
        string row;
        while (getline(istrm, row))
        {
            if(row.find(variable) != std::string::npos && row.find(parent) == std::string::npos) 
            {
                // cout << row;
                // Found another path. It has the variable but not the parent.
                if (row.find(" is between") != std::string::npos) {
                    
                    size_t operator_location = row.find(" is between");
                    string other_variable = row.substr(0, operator_location);

                    size_t and_locatiton =  row.find(" and");
                    size_t start_operand1 = operator_location + 12;
                    size_t operand1_length = and_locatiton - start_operand1;
                    string operand1 = row.substr(start_operand1, operand1_length);

                    size_t start_operand2 = and_locatiton + 5;
                    size_t operand2_length = row.size() - start_operand2;
                    string operand2 = row.substr(start_operand2, operand2_length);
                    
                    // cout << endl;
                    // cout << endl;
                    // cout << operand1 << " " << operand2 << " " << variable;
                    // cout << endl;
                    // cout << endl;
                    if (operand1 == variable || operand2 == variable) {
                        istrm.close();
                        if (operand1 == variable)
                            return getSide(find(other_variable, variable), find(operand2, variable));
                        if (operand2 == variable)
                            return getSide(find(other_variable, variable), find(operand1, variable));
                    }
                    // // We need to have 3 rules here;
                    // // 1. var = op2 + op1 / 2
                    // // 2. op2 = var * 2 - op1
                    // // 3. op1 = var * 2 - op2
                } else if (row.find(" from") != std::string::npos) {
                    size_t operator_location = row.find(" is ");
                    string other_variable = row.substr(0, operator_location);

                    size_t from_locatiton =  row.find(" from");
                    size_t start_operand1 = operator_location + 4;
                    size_t operand1_length = from_locatiton - start_operand1;
                    string operand1 = row.substr(start_operand1, operand1_length);

                    size_t start_operand2 = from_locatiton + 6;
                    size_t operand2_length = row.size() - start_operand2;
                    string operand2 = row.substr(start_operand2, operand2_length);
                    
                    // cout << endl;
                    // cout << endl;
                    // cout << operand1 << " " << operand2 << " " << variable;
                    // cout << endl;
                    // cout << endl;
                    
                    if (operand2 == variable) {
                        // Need to handle another case here. X is Z from Y means Y is -Z from X;
                        // However only handle if there isn't already a MID operation.
                        pair<int, int> xyshift = convertStringToXyPair(operand1);
                        string invertedXy = "";
                        invertedXy += to_string(-xyshift.first);
                        invertedXy += ",";
                        invertedXy += to_string(-xyshift.second);
                        istrm.close();
                        return shiftFrom(invertedXy, find(other_variable,variable));
                    }
                }  
            }
        }
        istrm.close();
    }

    return "-99999999, -99999999";
}

// Return type in the format of a string "X,Y"
string find(string variable, string parent) {
    cout << variable << " ";
    // Parent is passed in to make sure we don't find the rule that loop back to the parent.
    if (!map.count(variable)) // Not in rule, so we find the line that has it and infer.
    {
        findAnotherWay(variable, parent);
    }
    if (map[variable][0] == "AT") {
        cout << "AT" << endl;
        return map[variable][1];
    } else if (map[variable][0] == "BETWEEN") {
        cout << "BETWEEN" << endl;
        return middleOf(find(map[variable][1], variable), find(map[variable][2], variable));
    } else if (map[variable][0] == "SHIFT") {
        cout << "SHIFT" << endl;
        return shiftFrom(map[variable][1], find(map[variable][2],variable));
    }
    return "-99999999, -99999999"; // If this runs correctly it shouldn't reach here;
}

int main() {
    if (!istrm.is_open())
        cout << "failed to open " << filename << '\n';
    else
    {
        string row;
        while (getline(istrm, row))
        {
            parse(row);
        }
        
        // cout << map.count("CS"); 
        istrm.close();
    }
   
    // cout << find("SHOVEL","NONE") << endl;
    cout << find("X","NONE") << endl;
}