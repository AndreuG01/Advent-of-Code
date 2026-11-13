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

vector<string> all_points;
set<pair<int, int>> visited;

vector<pair<int, int>> neighbors(int row, int column) {
    vector<pair<int, int>> points;
    for (auto [i, j] : vector<pair<int, int>>{{row, column - 1}, {row, column + 1}, {row - 1, column}, {row + 1, column}}) {
        if (i >= 0 && i < (int)all_points.size() && j >= 0 && j < (int)all_points[0].size()) points.push_back({i, j});
    }
    return points;
}

int size_bassin(int row, int column) {
    if (all_points[row][column] == '9' || visited.count({row, column})) return 0;
    visited.insert({row, column});
    int total = 1;
    for (auto [i, j] : neighbors(row, column)) total += size_bassin(i, j);
    return total;
}

int main(int argc, char** argv) {
    all_points = read_lines(argv[1]);

    int part_1_res = 0;
    vector<int> bassin_sizes;

    for (int row = 0; row < (int)all_points.size(); row++) {
        for (int column = 0; column < (int)all_points[0].size(); column++) {
            bool low_point = true;
            for (auto [i, j] : neighbors(row, column)) {
                if (all_points[row][column] >= all_points[i][j]) low_point = false;
            }
            if (low_point) {
                part_1_res += all_points[row][column] - '0' + 1;
                bassin_sizes.push_back(size_bassin(row, column));
            }
        }
    }

    sort(bassin_sizes.rbegin(), bassin_sizes.rend());
    int part_2_res = bassin_sizes[0] * bassin_sizes[1] * bassin_sizes[2];

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
