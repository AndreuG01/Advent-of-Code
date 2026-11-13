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

int directions[4][2] = {{0, -1}, {1, 0}, {0, 1}, {-1, 0}};
vector<string> file_content;
int bounds_x, bounds_y, start_x, start_y;

bool gets_stuck(int extra_x, int extra_y) {
    int x = start_x, y = start_y, dir_idx = 0;
    // Remembering the state only when the guard turns is enough to spot a loop
    set<tuple<int, int, int>> turns;
    while (true) {
        int nx = x + directions[dir_idx][0], ny = y + directions[dir_idx][1];
        if (nx < 0 || nx > bounds_x || ny < 0 || ny > bounds_y) return false;
        if (file_content[ny][nx] == '#' || (nx == extra_x && ny == extra_y)) {
            if (!turns.insert({x, y, dir_idx}).second) return true;
            dir_idx = (dir_idx + 1) % 4;
        } else {
            x = nx;
            y = ny;
        }
    }
}

int main(int argc, char** argv) {
    file_content = read_lines(argv[1]);
    bounds_y = file_content.size() - 1;
    bounds_x = file_content[0].size() - 1;

    for (int i = 0; i <= bounds_y; i++) {
        size_t found = file_content[i].find('^');
        if (found != string::npos) {
            start_y = i;
            start_x = found;
        }
    }

    set<pair<int, int>> visited = {{start_x, start_y}};
    int x = start_x, y = start_y, dir_idx = 0;
    while (true) {
        int nx = x + directions[dir_idx][0], ny = y + directions[dir_idx][1];
        if (nx < 0 || nx > bounds_x || ny < 0 || ny > bounds_y) break;
        if (file_content[ny][nx] == '#') {
            dir_idx = (dir_idx + 1) % 4;
        } else {
            x = nx;
            y = ny;
            visited.insert({x, y});
        }
    }
    cout << "Part 1 res: " << visited.size() << '\n';

    // Part 2: an extra obstruction only changes the route if the guard would
    // walk into it, so the only candidates are the cells of the original route.
    int part_2_res = 0;
    for (auto [cx, cy] : visited) {
        if ((cx != start_x || cy != start_y) && gets_stuck(cx, cy)) part_2_res++;
    }
    cout << "Part 2 res: " << part_2_res << '\n';
}
