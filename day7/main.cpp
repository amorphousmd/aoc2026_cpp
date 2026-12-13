#include <Eigen/Dense>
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
using namespace Eigen;

// So we need to express the rule book into linear algebra rows
// Suppose we have rules like A is at (a1, a2) then we have
// (A, 1) = (a1,a2)
// And suppose we have rulees like C is middle of A and B
// (A, 1), (B,1), (C, -2) = (0, 0)
// So we could imagine a rule line of left side and right side
// Right side is always a pair
// Left side is a vector of pairs
// We we have the same number of rows as input.txt and the columns are 
// the count of unique variables.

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

void parse (const string& input_string) {
    if (input_string.find(" is at") != std::string::npos) {
        size_t operator_location = input_string.find(" is at");
        string variable = input_string.substr(0, operator_location);
        if (!unique_variables.count(variable))
            unique_variables.insert(variable);

        size_t start_operand = operator_location + 7;
        size_t operand_length = input_string.size() - start_operand; 
        string location = input_string.substr(start_operand, operand_length);

        vector<pair<string,int>> lhs_container;
        lhs_container.emplace_back(variable, 1);
        rules.emplace_back(lhs_container,convertStringToXyPair(location));
    } else if (input_string.find(" is between") != std::string::npos) {
        size_t operator_location = input_string.find(" is between");
        string variable = input_string.substr(0, operator_location);
        if (!unique_variables.count(variable))
            unique_variables.insert(variable);

        size_t and_locatiton =  input_string.find(" and");
        size_t start_operand1 = operator_location + 12;
        size_t operand1_length = and_locatiton - start_operand1;
        string operand1 = input_string.substr(start_operand1, operand1_length);
        if (!unique_variables.count(operand1))
            unique_variables.insert(operand1);

        size_t start_operand2 = and_locatiton + 5;
        size_t operand2_length = input_string.size() - start_operand2;
        string operand2 = input_string.substr(start_operand2, operand2_length);
        if (!unique_variables.count(operand2))
            unique_variables.insert(operand2);
        
        vector<pair<string,int>> lhs_container;
        lhs_container.emplace_back(operand1, 1);
        lhs_container.emplace_back(operand2, 1);
        lhs_container.emplace_back(variable, -2);
        rules.emplace_back(lhs_container, convertStringToXyPair("0,0"));
    } else if (input_string.find(" from") != std::string::npos) {
        // A is K from B -> A = B + K -> A - B = K 
        size_t operator_location = input_string.find(" is ");
        string variable = input_string.substr(0, operator_location);
        if (!unique_variables.count(variable))
            unique_variables.insert(variable);

        size_t from_locatiton =  input_string.find(" from");
        size_t start_operand1 = operator_location + 4;
        size_t operand1_length = from_locatiton - start_operand1;
        string operand1 = input_string.substr(start_operand1, operand1_length);
        if (!unique_variables.count(operand1))
            unique_variables.insert(operand1);

        size_t start_operand2 = from_locatiton + 6;
        size_t operand2_length = input_string.size() - start_operand2;
        string operand2 = input_string.substr(start_operand2, operand2_length);
        if (!unique_variables.count(operand2))
            unique_variables.insert(operand2);
        
        vector<pair<string,int>> lhs_container;
        lhs_container.emplace_back(variable, 1);
        lhs_container.emplace_back(operand2, -1);
        rules.emplace_back(lhs_container, convertStringToXyPair(operand1));
    } else {
        // This shouldn't happen.
        cout << "?" << "\n";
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
            parse(row);
        }
        // Parse to grab the rules. Then we create matrices.
        // Then eigen will solve them.
        // A . ? = B
        MatrixXd A(rules.size(), unique_variables.size());
        A.setZero();
        MatrixXd B(rules.size(), 2);
        B.setZero();

        for (size_t i = 0; i < rules.size(); i++)
        {
            Ruleline rl = rules[i];
            for (const auto& lhs_elem : rl.lhs) { // Vector of pairs
                // pair<string,int>
                A(i,getIndex(lhs_elem.first)) = lhs_elem.second;
            }
            B(i,0) = rl.rhs.first;
            B(i,1) = rl.rhs.second;
        }
        
        MatrixXd sol = A.completeOrthogonalDecomposition().solve(B);
        cout << llround(sol(getIndex("SHOVEL"), 0)) << "," << llround(sol(getIndex("SHOVEL"), 1)) << "\n";
        cout << llround(sol(getIndex("X"), 0)) << "," << llround(sol(getIndex("X"), 1)) << "\n";
        
        istrm.close();
    }
}