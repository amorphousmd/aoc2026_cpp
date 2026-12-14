#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <algorithm>

using namespace std;

const int N = 140;
char map[N][N];

enum Side {
    TOP,
    RIGHT,
    BOT,
    LEFT
};

enum Status {
    UNRESOLVED,
    BOUNDED,
    FORCED
};


// We will resolve every cell that is '.'
// A cell is considered resolvable when there are 2 sides bounded
// which means can not connected or there are 2 sides forced, which 
// means it must connect to these 2 sides. 
char resolve(int row, int col) {
    if (map[row][col] != '.')
        return '?'; // Will use ? as resolution fail.
    // Will run checks here.
    unordered_map<Side, Status> resolution_status = {
        {TOP, UNRESOLVED},
        {RIGHT, UNRESOLVED},
        {BOT, UNRESOLVED},
        {LEFT, UNRESOLVED}
    };

    // Left check.
    // cout << col - 1;
    if (col - 1 < 0) {
        resolution_status[LEFT] = BOUNDED;
    } else {
        char char_to_check = map[row][col - 1];
        if (char_to_check == '#' || char_to_check == 'J' || char_to_check == '7' || char_to_check == '|')
            resolution_status[LEFT] = BOUNDED;
        if (char_to_check == 'L' || char_to_check == 'F' || char_to_check == '-')
            resolution_status[LEFT] = FORCED;
    }
    // Right check.
    if (col + 1 >= N) {
        resolution_status[RIGHT] = BOUNDED;
    } else {
        char char_to_check = map[row][col + 1];
        if (char_to_check == '#' || char_to_check == 'L' || char_to_check == 'F' || char_to_check == '|')
            resolution_status[RIGHT] = BOUNDED;
        if (char_to_check == 'J' || char_to_check == '7' || char_to_check == '-')
            resolution_status[RIGHT] = FORCED;
    }
    // Top check.
    if (row - 1 < 0) {
        resolution_status[TOP] = BOUNDED;
    } else {
        char char_to_check = map[row - 1][col];
        if (char_to_check == '#' || char_to_check == 'J' || char_to_check == 'L' || char_to_check == '-')
            resolution_status[TOP] = BOUNDED;
        if (char_to_check == '7' || char_to_check == 'F' || char_to_check == '|')
            resolution_status[TOP] = FORCED;
    }
    // Bottom check.
    if (row + 1 >= N) {
        resolution_status[BOT] = BOUNDED;
    } else {
        char char_to_check = map[row + 1][col];
        if (char_to_check == '#' || char_to_check == 'F' || char_to_check == '7' || char_to_check == '-')
            resolution_status[BOT] = BOUNDED;
        if (char_to_check == 'L' || char_to_check == 'J' || char_to_check == '|')
            resolution_status[BOT] = FORCED;
    }
    
    // for (auto x : resolution_status)
    //     cout << x.first << x.second << endl;

    // return '?';
    if ((resolution_status[TOP] == FORCED && resolution_status[RIGHT] == FORCED) || 
        (resolution_status[BOT] == BOUNDED && resolution_status[LEFT] == BOUNDED))
        return 'L'; // resolution for top and right forced.
    if ((resolution_status[TOP] == FORCED && resolution_status[LEFT] == FORCED) || 
        (resolution_status[BOT] == BOUNDED && resolution_status[RIGHT] == BOUNDED))
        return 'J'; // resolution for top and left forced.
    if ((resolution_status[BOT] == FORCED && resolution_status[RIGHT] == FORCED) || 
        (resolution_status[TOP] == BOUNDED && resolution_status[LEFT] == BOUNDED))
        return 'F'; // resolution for bottom and right forced.
    if ((resolution_status[BOT] == FORCED && resolution_status[LEFT] == FORCED) || 
        (resolution_status[TOP] == BOUNDED && resolution_status[RIGHT] == BOUNDED))
        return '7'; // resolution for bottom and left forced.
    if ((resolution_status[LEFT] == FORCED && resolution_status[RIGHT] == FORCED) || 
        (resolution_status[TOP] == BOUNDED && resolution_status[BOT] == BOUNDED))
        return '-'; // resolution for left and right forced.
    if ((resolution_status[TOP] == FORCED && resolution_status[BOT] == FORCED) || 
        (resolution_status[LEFT] == BOUNDED && resolution_status[RIGHT] == BOUNDED))
        return '|'; // resolution for top and bottom forced.
    return '?'; // Default return if no resolution is found.
}

// Return the amount of dots in the problem.
int getDotCount() {
    int count = 0;
    for (size_t i = 0; i < N; i++)
    {
        for (size_t j = 0; j < N; j++)
        {
            if (map[i][j] == '.')
                count++;
        }   
    }
    return count;
}

void massResolve() {
    for (size_t i = 0; i < N; i++)
    {
        for (size_t j = 0; j < N; j++)
        {
            char r = resolve(i, j);
            if (r != '?')
                map[i][j] = r;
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
        string row_line;

        string total_string;
        size_t row = 0;
        while (istrm >> row_line)
        {
            for (size_t i = 0; i < row_line.size(); i++)
            {
                map[row][i] = row_line[i];
            }
            row++;
        }
        istrm.close();
    }

    // for (size_t i = 0; i < N; i++)
    // {
    //     for (size_t j = 0; j < N; j++)
    //     {
    //         cout << map[i][j];
    //     }
    //     cout << "\n";
    // }

    // cout << endl;
    while (1)
    {
        int before = getDotCount();
        massResolve();
        int after = getDotCount();
        if (after == before)
            break; // Can't improve anymore, final solution.
    }

    unordered_map<char, int> price_table = {
        {'|',2},
        {'-',3},
        {'F',5},
        {'7',7},
        {'L',11},
        {'J',13},
    };
    
    long long time = 0;
    for (size_t i = 0; i < N; i++)
    {
        for (size_t j = 0; j < N; j++)
        {
            cout << map[i][j];
            // cout << j << "\n";
            // cout << price_table[map[i][j]] << " * ";
            time += (long long)price_table[map[i][j]] * (long long)(1 + j * 1000 + i);
            // cout << time << endl;
        }
        cout << "\n";
    }
    cout << time;
}