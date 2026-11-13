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

const int WALL = -2, EMPTY = -1;

// Runs the robot on the map with every tile `width` cells wide, and returns the sum of the box coordinates
ll simulate(const vector<string>& grid, const string& movements, int width) {
    // cells[x][y] is a wall, empty, or the index of the box on it
    vector<vector<int>> cells(grid.size(), vector<int>(grid[0].size() * width, EMPTY));
    vector<vector<pair<int, int>>> boxes;
    int curr_x = 0, curr_y = 0;
    for (size_t x = 0; x < grid.size(); x++) {
        for (size_t y = 0; y < grid[x].size(); y++) {
            char tile = grid[x][y];
            if (tile == '@') {
                curr_x = x;
                curr_y = y * width;
            } else if (tile == '#') {
                for (int i = 0; i < width; i++) cells[x][y * width + i] = WALL;
            } else if (tile == 'O') {
                vector<pair<int, int>> positions;
                for (int i = 0; i < width; i++) {
                    positions.push_back({x, y * width + i});
                    cells[x][y * width + i] = boxes.size();
                }
                boxes.push_back(positions);
            }
        }
    }

    map<char, pair<int, int>> offsets = {{'<', {0, -1}}, {'^', {-1, 0}}, {'>', {0, 1}}, {'v', {1, 0}}};
    for (char direction : movements) {
        auto [dx, dy] = offsets[direction];
        int new_x = curr_x + dx, new_y = curr_y + dy;
        if (cells[new_x][new_y] == WALL) continue;

        // Every box pushed by the robot or by another pushed box moves, unless one of them hits a wall
        bool can_move = true;
        vector<int> update_boxes;
        if (cells[new_x][new_y] != EMPTY) update_boxes.push_back(cells[new_x][new_y]);
        for (size_t i = 0; i < update_boxes.size() && can_move; i++) {
            for (auto [x, y] : boxes[update_boxes[i]]) {
                int touching = cells[x + dx][y + dy];
                if (touching == WALL) {
                    can_move = false;
                } else if (touching != EMPTY && find(update_boxes.begin(), update_boxes.end(), touching) == update_boxes.end()) {
                    update_boxes.push_back(touching);
                }
            }
        }
        if (!can_move) continue;

        for (int idx : update_boxes) {
            for (auto [x, y] : boxes[idx]) cells[x][y] = EMPTY;
        }
        for (int idx : update_boxes) {
            for (auto& [x, y] : boxes[idx]) {
                x += dx;
                y += dy;
                cells[x][y] = idx;
            }
        }
        curr_x = new_x;
        curr_y = new_y;
    }

    ll res = 0;
    for (const auto& box : boxes) res += box[0].first * 100 + box[0].second;
    return res;
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    vector<string> grid;
    string movements;
    bool reading_grid = true;
    for (const string& line : file_content) {
        if (line.empty()) reading_grid = false;
        else if (reading_grid) grid.push_back(line);
        else movements += line;
    }

    cout << "Part 1 res: " << simulate(grid, movements, 1) << '\n';
    cout << "Part 2 res: " << simulate(grid, movements, 2) << '\n';
}
