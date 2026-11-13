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

// Number of tiles of the shortest path, or 0 if there is no path
int bfs_path(const vector<Pos>& blocked_positions, int dims) {
    vector<vector<int>> tiles(dims, vector<int>(dims, 0));  // Tiles on the way here, -1 if blocked
    for (auto [x, y] : blocked_positions) tiles[x][y] = -1;

    int directions[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    deque<Pos> queue = {{0, 0}};
    tiles[0][0] = 1;
    while (!queue.empty()) {
        auto [x, y] = queue.front();
        queue.pop_front();
        if (x == dims - 1 && y == dims - 1) return tiles[x][y];
        for (auto& direction : directions) {
            int nx = x + direction[0], ny = y + direction[1];
            if (nx >= 0 && nx < dims && ny >= 0 && ny < dims && tiles[nx][ny] == 0) {
                tiles[nx][ny] = tiles[x][y] + 1;
                queue.push_back({nx, ny});
            }
        }
    }
    return 0;
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    int num_bytes = 1024;
    vector<Pos> blocked_positions, part1_blocked_positions;
    for (int i = 0; i < (int)file_content.size(); i++) {
        vector<string> parts = split(file_content[i], ',');
        Pos position = {stoi(parts[1]), stoi(parts[0])};
        blocked_positions.push_back(position);
        if (i <= num_bytes) part1_blocked_positions.push_back(position);
    }

    int dims = 71;
    int part_1_res = bfs_path(part1_blocked_positions, dims) - 1;

    // Binary search for part 2, to do a "speeded up brute force approach"
    int left = 0, right = blocked_positions.size() - 1;
    int first_failure = -1;
    while (left <= right) {
        int idx = left + (right - left) / 2;
        vector<Pos> blocked(blocked_positions.begin(), blocked_positions.begin() + idx);
        if (bfs_path(blocked, dims) > 0) {
            left = idx + 1;
        } else {
            first_failure = idx;
            right = idx - 1;
        }
    }

    // Reverse it because we have reversed it when reading the input. Without
    // any failure the index counts from the end, as a negative index does in Python.
    int last = first_failure - 1;
    if (last < 0) last += blocked_positions.size();
    Pos first_pos = blocked_positions[last];

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << first_pos.second << ',' << first_pos.first << '\n';
}
