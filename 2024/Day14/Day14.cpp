#include <algorithm>
#include <array>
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

typedef pair<int, int> Pos;

int num_rows, num_cols;

void print_grid(const vector<Pos>& positions) {
    map<Pos, int> pos_dict;
    for (const Pos& pos : positions) pos_dict[pos]++;
    for (int x = 0; x < num_rows; x++) {
        string row;
        for (int y = 0; y < num_cols; y++) {
            row += pos_dict.count({x, y}) ? to_string(pos_dict[{x, y}]) : ".";
        }
        cout << row << '\n';
    }
}

ll part_1(const vector<Pos>& final_positions) {
    ll first = 0, second = 0, third = 0, fourth = 0;
    for (auto [x, y] : final_positions) {
        if (x < num_rows / 2 && y < num_cols / 2) first++;
        if (x > num_rows / 2 && y < num_cols / 2) second++;
        if (x < num_rows / 2 && y > num_cols / 2) third++;
        if (x > num_rows / 2 && y > num_cols / 2) fourth++;
    }
    return first * second * third * fourth;
}

int get_connected_components(const vector<Pos>& positions) {
    vector<vector<int>> grid(num_rows, vector<int>(num_cols, 0));
    for (auto [r, c] : positions) grid[r][c] = 1;

    int offsets[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    int count = 0;
    for (auto [start_row, start_col] : positions) {
        if (grid[start_row][start_col] != 1) continue;
        count++;
        // Visited cells are marked with a 2
        vector<Pos> queue = {{start_row, start_col}};
        grid[start_row][start_col] = 2;
        while (!queue.empty()) {
            auto [r, c] = queue.back();
            queue.pop_back();
            for (auto& offset : offsets) {
                int nr = r + offset[0], nc = c + offset[1];
                if (nr >= 0 && nr < num_rows && nc >= 0 && nc < num_cols && grid[nr][nc] == 1) {
                    grid[nr][nc] = 2;
                    queue.push_back({nr, nc});
                }
            }
        }
    }
    return count;
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    vector<Pos> positions, velocities;
    for (const string& line : file_content) {
        int y, x, vy, vx;
        sscanf(line.c_str(), "p=%d,%d v=%d,%d", &y, &x, &vy, &vx);
        positions.push_back({x, y});
        velocities.push_back({vx, vy});
        num_rows = max(num_rows, x + 1);
        num_cols = max(num_cols, y + 1);
    }

    int num_steps = 10000;
    ll part_1_res = 0;
    int part_2_res = 0;
    vector<Pos> part_2_positions;
    for (int i = 0; i < num_steps; i++) {
        for (size_t robot = 0; robot < positions.size(); robot++) {
            auto [x, y] = positions[robot];
            auto [vx, vy] = velocities[robot];
            positions[robot] = {((x + vx) % num_rows + num_rows) % num_rows, ((y + vy) % num_cols + num_cols) % num_cols};
        }
        if (i == 99) part_1_res = part_1(positions);
        if (get_connected_components(positions) <= 300) {  // 300 found by trial and error
            part_2_res = i + 1;
            part_2_positions = positions;
            break;
        }
    }

    cout << "Part 1 res: " << part_1_res << '\n';
    print_grid(part_2_positions);
    cout << "Part 2 res: " << part_2_res << '\n';
}
