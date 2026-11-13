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

typedef set<pair<int, int>> Points;

int get_perimeter(const Points& points) {
    int perimeter = 0;
    for (auto [x, y] : points) {
        int count = points.count({x - 1, y}) + points.count({x + 1, y}) + points.count({x, y - 1}) + points.count({x, y + 1});
        perimeter += 4 - count;
    }
    return perimeter;
}

int get_sides(const Points& points) {
    // A polygon has as many sides as corners, so count the corners of every
    // cell. Looking at two perpendicular neighbours (and the cell diagonal to
    // both): if neither is in the region it is an outer corner, and if both
    // are but the diagonal isn't it is an inner corner.
    int corners = 0;
    int offsets[4][2] = {{-1, -1}, {-1, 1}, {1, -1}, {1, 1}};
    for (auto [x, y] : points) {
        for (auto& offset : offsets) {
            int dx = offset[0], dy = offset[1];
            bool side_a = points.count({x + dx, y});
            bool side_b = points.count({x, y + dy});
            bool diagonal = points.count({x + dx, y + dy});
            if (!side_a && !side_b) corners++;
            else if (side_a && side_b && !diagonal) corners++;
        }
    }
    return corners;
}

Points dfs(int x, int y, vector<vector<bool>>& visited, const vector<string>& grid) {
    int rows = grid.size(), cols = grid[0].size();
    int offsets[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    vector<pair<int, int>> stack = {{x, y}};
    Points region;
    while (!stack.empty()) {
        auto [cx, cy] = stack.back();
        stack.pop_back();
        if (visited[cx][cy]) continue;
        visited[cx][cy] = true;
        region.insert({cx, cy});
        for (auto& offset : offsets) {
            int nx = cx + offset[0], ny = cy + offset[1];
            if (nx >= 0 && nx < rows && ny >= 0 && ny < cols && !visited[nx][ny] && grid[nx][ny] == grid[x][y]) {
                stack.push_back({nx, ny});
            }
        }
    }
    return region;
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);
    int rows = file_content.size(), cols = file_content[0].size();
    vector<vector<bool>> visited(rows, vector<bool>(cols, false));

    ll part_1_res = 0;
    ll part_2_res = 0;
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if (visited[r][c]) continue;
            Points region = dfs(r, c, visited, file_content);
            part_1_res += (ll)region.size() * get_perimeter(region);
            part_2_res += (ll)region.size() * get_sides(region);
        }
    }

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
