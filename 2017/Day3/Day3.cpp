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

int main(int argc, char** argv) {
    int target = stoi(read_text(argv[1]));

    int part_1_res = 0;
    int part_2_res = 0;

    // Square n is the last one of ring r when n = (2r + 1)^2
    int ring = 0;
    while ((2 * ring + 1) * (2 * ring + 1) < target) ring++;

    if (ring > 0) {
        // Within a ring, the distance to the middle of a side repeats every 2r squares
        int side = 2 * ring;
        int offset = (target - (2 * ring - 1) * (2 * ring - 1) - ring) % side;
        if (offset < 0) offset += side;
        part_1_res = ring + min(offset, side - offset);
    }

    // Walk the spiral: the side length grows by one every two turns
    map<pair<int, int>, int> values;
    values[{0, 0}] = 1;
    int x = 0, y = 0, dx = 1, dy = 0, side = 1;
    while (part_2_res <= target) {
        for (int turn = 0; turn < 2; turn++) {
            for (int step = 0; step < side; step++) {
                x += dx;
                y += dy;
                int total = 0;
                for (int i = -1; i <= 1; i++) {
                    for (int j = -1; j <= 1; j++) {
                        auto found = values.find({x + i, y + j});
                        if (found != values.end()) total += found->second;
                    }
                }
                values[{x, y}] = total;
                if (total > target && part_2_res <= target) part_2_res = total;
            }
            int old_dx = dx;
            dx = -dy;
            dy = old_dx;
        }
        side++;
    }

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
