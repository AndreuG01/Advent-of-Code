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

typedef array<int, 3> Cell;  // x, y, level
typedef vector<Cell> (*Neighbours)(const Cell&);

vector<Cell> flat_neighbours(const Cell& bug) {
    auto [x, y, level] = bug;
    vector<Cell> cells;
    for (Cell cell : vector<Cell>{{x + 1, y, level}, {x - 1, y, level}, {x, y + 1, level}, {x, y - 1, level}}) {
        if (0 <= cell[0] && cell[0] < 5 && 0 <= cell[1] && cell[1] < 5) cells.push_back(cell);
    }
    return cells;
}

vector<Cell> recursive_neighbours(const Cell& bug) {
    auto [x, y, level] = bug;
    vector<Cell> cells;
    const int DX[] = {1, -1, 0, 0};
    const int DY[] = {0, 0, 1, -1};
    for (int d = 0; d < 4; d++) {
        int dx = DX[d], dy = DY[d];
        int nx = x + dx, ny = y + dy;
        if (nx < 0 || nx > 4 || ny < 0 || ny > 4) {
            // Out of this grid: the tile next to the centre, one level up
            cells.push_back({2 + dx, 2 + dy, level - 1});
        } else if (nx == 2 && ny == 2) {
            // Into the centre: the whole facing edge, one level down
            for (int i = 0; i < 5; i++) {
                if (dx != 0) cells.push_back({dx == 1 ? 0 : 4, i, level + 1});
                else cells.push_back({i, dy == 1 ? 0 : 4, level + 1});
            }
        } else {
            cells.push_back({nx, ny, level});
        }
    }
    return cells;
}

set<Cell> step(const set<Cell>& bugs, Neighbours neighbours) {
    map<Cell, int> counts;
    for (const Cell& bug : bugs) {
        for (const Cell& cell : neighbours(bug)) counts[cell]++;
    }
    set<Cell> new_bugs;
    for (const auto& [cell, count] : counts) {
        if (count == 1 || (count == 2 && !bugs.count(cell))) new_bugs.insert(cell);
    }
    return new_bugs;
}

ll biodiversity(const set<Cell>& bugs) {
    ll total = 0;
    for (const Cell& bug : bugs) total += 1LL << (bug[1] * 5 + bug[0]);
    return total;
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);
    set<Cell> bugs;
    for (size_t y = 0; y < file_content.size(); y++) {
        for (size_t x = 0; x < file_content[y].size(); x++) {
            if (file_content[y][x] == '#') bugs.insert({(int)x, (int)y, 0});
        }
    }

    set<ll> seen;
    set<Cell> state = bugs;
    while (!seen.count(biodiversity(state))) {
        seen.insert(biodiversity(state));
        state = step(state, flat_neighbours);
    }
    ll part_1_res = biodiversity(state);

    state.clear();
    for (const Cell& bug : bugs) {
        if (bug[0] != 2 || bug[1] != 2) state.insert(bug);
    }
    for (int i = 0; i < 200; i++) state = step(state, recursive_neighbours);
    size_t part_2_res = state.size();

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
