#include <algorithm>
#include <array>
#include <cctype>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <functional>
#include <iostream>
#include <map>
#include <numeric>
#include <queue>
#include <random>
#include <regex>
#include <set>
#include <sstream>
#include <string>
#include <tuple>
#include <unordered_map>
#include <vector>
using namespace std;

typedef long long ll;

string read_text(const char* path) {
    ifstream file(path);
    stringstream buffer;
    buffer << file.rdbuf();
    string text = buffer.str();
    while (!text.empty() && isspace((unsigned char)text.back())) text.pop_back();
    return text;
}

vector<string> read_lines(const char* path) {
    stringstream text(read_text(path));
    vector<string> lines;
    string line;
    while (getline(text, line)) lines.push_back(line);
    return lines;
}

vector<string> split(const string& s, char sep = ' ') {
    vector<string> parts;
    stringstream stream(s);
    string part;
    while (getline(stream, part, sep)) parts.push_back(part);
    return parts;
}

vector<ll> find_numbers(const string& s) {
    // Every integer in the text, with its sign
    vector<ll> numbers;
    size_t i = 0;
    while (i < s.size()) {
        bool negative = s[i] == '-' && i + 1 < s.size() && isdigit((unsigned char)s[i + 1]);
        if (negative || isdigit((unsigned char)s[i])) {
            size_t used;
            numbers.push_back(stoll(s.substr(i), &used));
            i += used;
        } else {
            i += 1;
        }
    }
    return numbers;
}

// Moves everybody of one herd at once. Returns if anybody moved.
bool move_herd(vector<string>& sea_floor, char herd, int row_step, int column_step) {
    int num_rows = sea_floor.size();
    int num_columns = sea_floor[0].size();
    vector<array<int, 4>> moves;
    for (int i = 0; i < num_rows; i++) {
        for (int j = 0; j < num_columns; j++) {
            int next_row = (i + row_step) % num_rows;
            int next_column = (j + column_step) % num_columns;
            if (sea_floor[i][j] == herd && sea_floor[next_row][next_column] == '.') {
                moves.push_back({i, j, next_row, next_column});
            }
        }
    }
    for (const auto& move : moves) {
        sea_floor[move[0]][move[1]] = '.';
        sea_floor[move[2]][move[3]] = herd;
    }
    return !moves.empty();
}

int main(int argc, char** argv) {
    vector<string> sea_floor = read_lines(argv[1]);

    int part_1_res = 1;
    int part_2_res = 0;  // Day 25 has no puzzle for part 2

    while (true) {
        bool moved_east = move_herd(sea_floor, '>', 0, 1);
        bool moved_south = move_herd(sea_floor, 'v', 1, 0);
        if (!moved_east && !moved_south) break;
        part_1_res += 1;
    }

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
