#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <deque>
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

typedef pair<int, int> Point;

vector<string> grid;
int width, height;
map<Point, pair<Point, int>> portals;  // portals[cell] = (where it leads, how the level changes)
Point start_cell, end_cell;

bool is_upper(int x, int y) {
    return x < width && y < height && isupper((unsigned char)grid[y][x]);
}

bool is_outer(Point cell) {
    return cell.first == 2 || cell.second == 2 || cell.first == width - 3 || cell.second == height - 3;
}

int shortest_path(bool recursive) {
    deque<tuple<Point, int, int>> queue = {{start_cell, 0, 0}};
    set<pair<Point, int>> seen = {{start_cell, 0}};
    const int DX[] = {1, -1, 0, 0};
    const int DY[] = {0, 0, 1, -1};
    while (!queue.empty()) {
        auto [cell, level, steps] = queue.front();
        queue.pop_front();
        if (cell == end_cell && level == 0) return steps;
        vector<pair<Point, int>> moves;
        for (int i = 0; i < 4; i++) {
            int nx = cell.first + DX[i], ny = cell.second + DY[i];
            if (grid[ny][nx] == '.') moves.push_back({{nx, ny}, level});
        }
        auto portal = portals.find(cell);
        if (portal != portals.end()) {
            auto [target, change] = portal->second;
            if (!recursive) moves.push_back({target, 0});
            else if (0 <= level + change && level + change <= (int)portals.size()) moves.push_back({target, level + change});
        }
        for (const auto& state : moves) {
            if (seen.insert(state).second) queue.push_back({state.first, state.second, steps + 1});
        }
    }
    return 0;
}

int main(int argc, char** argv) {
    // read_lines keeps the spaces at the start of the lines, which matter here
    grid = read_lines(argv[1]);
    height = grid.size();
    width = 0;
    for (const string& line : grid) width = max(width, (int)line.size());
    for (string& line : grid) line.resize(width, ' ');

    // labels[name] = the open cells next to that label
    map<string, vector<Point>> labels;
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (!is_upper(x, y)) continue;
            // Each label is read once, from its first letter
            string name;
            Point cell;
            if (is_upper(x + 1, y)) {
                name = string() + grid[y][x] + grid[y][x + 1];
                cell = x + 2 < width && grid[y][x + 2] == '.' ? Point(x + 2, y) : Point(x - 1, y);
            } else if (is_upper(x, y + 1)) {
                name = string() + grid[y][x] + grid[y + 1][x];
                cell = y + 2 < height && grid[y + 2][x] == '.' ? Point(x, y + 2) : Point(x, y - 1);
            } else {
                continue;
            }
            labels[name].push_back(cell);
        }
    }

    for (const auto& [name, cells] : labels) {
        if (cells.size() == 2) {
            portals[cells[0]] = {cells[1], is_outer(cells[0]) ? -1 : 1};
            portals[cells[1]] = {cells[0], is_outer(cells[1]) ? -1 : 1};
        }
    }
    start_cell = labels["AA"][0];
    end_cell = labels["ZZ"][0];

    cout << "Part 1 res: " << shortest_path(false) << '\n';
    cout << "Part 2 res: " << shortest_path(true) << '\n';
}
