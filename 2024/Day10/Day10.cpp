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

vector<string> grid;

// Returns how many paths reach a 9 from (x, y), noting which 9s they end in
int find_all_paths(int x, int y, set<pair<int, int>>& destinations) {
    if (grid[x][y] == '9') {
        destinations.insert({x, y});
        return 1;
    }
    int offsets[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    int paths = 0;
    for (auto& offset : offsets) {
        int nx = x + offset[0], ny = y + offset[1];
        if (nx >= 0 && nx < (int)grid.size() && ny >= 0 && ny < (int)grid[0].size() && grid[nx][ny] - grid[x][y] == 1) {
            paths += find_all_paths(nx, ny, destinations);
        }
    }
    return paths;
}

int main(int argc, char** argv) {
    grid = read_lines(argv[1]);

    int part_1_res = 0;
    int part_2_res = 0;
    for (size_t i = 0; i < grid.size(); i++) {
        for (size_t j = 0; j < grid[0].size(); j++) {
            if (grid[i][j] == '0') {
                set<pair<int, int>> destinations;
                part_2_res += find_all_paths(i, j, destinations);
                part_1_res += destinations.size();
            }
        }
    }

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
