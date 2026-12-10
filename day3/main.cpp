#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    string filename = "input.txt";
    ifstream istrm(filename);
    int grid_size = 1; 

    if (!istrm.is_open())
        cout << "failed to open " << filename << '\n';
    else
    {
        string row_line;
        istrm >> row_line;
        grid_size = row_line.size();

        istrm.close();
    }

    
    vector<vector<char>> map(grid_size, vector<char>(grid_size));
    istrm.open(filename);

    if (!istrm.is_open())
        cout << "failed to open " << filename << '\n';
    else
    {
        int row = 0;
        string row_line;
        while (istrm >> row_line)
        {
            for (size_t col = 0; col < grid_size; col++)
            {
                map[row][col] = row_line.at(col);
            }
            row++;
        }
        
        int count = 0;

        // Problem 1.
        for (size_t window_size = 1; window_size < grid_size; window_size++)
        {
            for (size_t row = 0; row < grid_size - window_size; row++)
            {
                for (size_t col = 0; col < grid_size - window_size; col++)
                {
                    char top_left = map[row][col];
                    char top_right = map[row][col + window_size];
                    char bottom_left = map[row + window_size][col];
                    char bottom_right = map[row + window_size][col + window_size];
                    
                    if (top_left == '#' && top_right == '#' && bottom_left == '#' && bottom_right == '#')
                    {
                        count++;
                    }
                    
                }
            }
        }
        cout << count << endl;

        count = 0;
        // Problem 2.
        for (size_t window_size = 1; window_size < grid_size; window_size++)
        {
            for (size_t row = 0; row < grid_size - window_size; row++)
            {
                for (size_t col = 0; col < grid_size - window_size; col++)
                {
                    for (size_t sliding = 0; sliding < window_size; sliding++)
                    {
                        /* code */
                        char top_left = map[row][col + sliding];
                        char top_right = map[row + sliding][col + window_size];
                        char bottom_left = map[row + window_size - sliding][col];
                        char bottom_right = map[row + window_size][col + window_size - sliding];
                        
                        if (top_left == '#' && top_right == '#' && bottom_left == '#' && bottom_right == '#')
                        {
                            count++;
                        }
                    }
                }
            }
        }
        
        cout << count << endl;
        istrm.close();
    }

}