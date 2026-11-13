#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace std;

bool is_part(char c) {
    return c != '.' && !isdigit(c);
}

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    vector<string> file_content;
    string line;
    while (getline(file, line)) {
        if (!line.empty()) file_content.push_back(line);
    }

    int num_rows = file_content.size();
    int num_cols = file_content[0].size();

    long part_1_res = 0;
    long part_2_res = 0;
    map<int, vector<long>> gear_info;

    for (int i = 0; i < num_rows; i++) {
        int j = 0;
        while (j < num_cols) {
            if (!isdigit(file_content[i][j])) {
                j++;
                continue;
            }
            int start = j;
            while (j < num_cols && isdigit(file_content[i][j])) j++;
            int end = j - 1;
            long num = stol(file_content[i].substr(start, end - start + 1));

            // Look at every cell around the number
            bool is_part_number = false;
            for (int row = i - 1; row <= i + 1; row++) {
                for (int col = start - 1; col <= end + 1; col++) {
                    if (row < 0 || row >= num_rows || col < 0 || col >= num_cols) continue;
                    if (row == i && col >= start && col <= end) continue;
                    char sym = file_content[row][col];
                    is_part_number = is_part_number || is_part(sym);
                    if (sym == '*') gear_info[row * num_cols + col].push_back(num);
                }
            }
            if (is_part_number) part_1_res += num;
        }
    }

    for (auto& [key, val] : gear_info) {
        if (val.size() == 2) part_2_res += val[0] * val[1];
    }

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
