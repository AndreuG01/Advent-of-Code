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

bool in_bounds(int x, int y, int max_x, int max_y) {
    return x >= 0 && x <= max_x && y >= 0 && y <= max_y;
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    map<char, vector<pair<int, int>>> antennas;
    int max_x = file_content.size() - 1;
    int max_y = file_content[0].size() - 1;
    for (int x = 0; x <= max_x; x++) {
        for (int y = 0; y <= max_y; y++) {
            if (file_content[x][y] != '.') antennas[file_content[x][y]].push_back({x, y});
        }
    }

    int num_generate = file_content.size();
    set<pair<int, int>> antinodes_1, antinodes_2;
    for (auto& [character, vals] : antennas) {
        for (size_t i = 0; i < vals.size(); i++) {
            for (size_t j = i + 1; j < vals.size(); j++) {
                auto [x1, y1] = vals[i];
                auto [x2, y2] = vals[j];
                int offset_x = x2 - x1, offset_y = y2 - y1;

                if (in_bounds(x1 - offset_x, y1 - offset_y, max_x, max_y)) antinodes_1.insert({x1 - offset_x, y1 - offset_y});
                if (in_bounds(x2 + offset_x, y2 + offset_y, max_x, max_y)) antinodes_1.insert({x2 + offset_x, y2 + offset_y});

                for (int t = 0; t < num_generate; t++) {
                    int tmp1_x = x1 - offset_x * t, tmp1_y = y1 - offset_y * t;
                    int tmp2_x = x2 + offset_x * t, tmp2_y = y2 + offset_y * t;
                    if (in_bounds(tmp1_x, tmp1_y, max_x, max_y)) antinodes_2.insert({tmp1_x, tmp1_y});
                    if (in_bounds(tmp2_x, tmp2_y, max_x, max_y)) antinodes_2.insert({tmp2_x, tmp2_y});
                }
            }
        }
    }

    cout << "Part 1 res: " << antinodes_1.size() << '\n';
    cout << "Part 2 res: " << antinodes_2.size() << '\n';
}
