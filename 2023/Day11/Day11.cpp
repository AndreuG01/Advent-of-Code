#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

long solve(const vector<pair<long, long>>& positions, long increase, const vector<int>& double_rows, const vector<int>& double_cols) {
    long res = 0;
    for (size_t i = 0; i < positions.size(); i++) {
        for (size_t j = i + 1; j < positions.size(); j++) {
            auto [row_a, col_a] = positions[i];
            auto [row_b, col_b] = positions[j];

            long length = 0;
            for (int row : double_rows) {
                if (min(row_a, row_b) <= row && row <= max(row_a, row_b)) length++;
            }
            for (int col : double_cols) {
                if (min(col_a, col_b) <= col && col <= max(col_a, col_b)) length++;
            }

            // Manhattan distance between the pair of galaxies
            res += labs(row_a - row_b) + labs(col_a - col_b) + length * increase;
        }
    }
    return res;
}

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    vector<string> file_content;
    string line;
    while (getline(file, line)) {
        if (!line.empty()) file_content.push_back(line);
    }

    // First, expand the input
    vector<int> double_rows;
    vector<int> double_cols;

    for (size_t i = 0; i < file_content.size(); i++) {
        if (file_content[i].find('#') == string::npos) double_rows.push_back(i);
    }

    for (size_t j = 0; j < file_content[0].size(); j++) {
        bool empty_col = true;
        for (const string& row : file_content) {
            if (row[j] == '#') empty_col = false;
        }
        if (empty_col) double_cols.push_back(j);
    }

    // Store positions where galaxies are included
    vector<pair<long, long>> positions;
    for (size_t i = 0; i < file_content.size(); i++) {
        for (size_t j = 0; j < file_content[0].size(); j++) {
            if (file_content[i][j] == '#') positions.push_back({i, j});
        }
    }

    cout << "Part 1 res: " << solve(positions, 1, double_rows, double_cols) << endl;
    cout << "Part 2 res: " << solve(positions, 999999, double_rows, double_cols) << endl;
}
