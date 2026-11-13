#include <algorithm>
#include <array>
#include <cstdint>
#include <cmath>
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

int favourite;

bool is_open(int x, int y) {
    int number = x * x + 3 * x + 2 * x * y + y + y * y + favourite;
    return __builtin_popcount(number) % 2 == 0;
}

int main(int argc, char** argv) {
    favourite = stoi(read_text(argv[1]));

    int part_1_res = 0;
    int part_2_res = 0;

    // The example walks to another place
    bool is_example = string(argv[1]).find("example") != string::npos;
    pair<int, int> target = is_example ? make_pair(7, 4) : make_pair(31, 39);

    map<pair<int, int>, int> steps = {{{1, 1}, 0}};
    queue<pair<int, int>> places;
    places.push({1, 1});
    while (!places.empty()) {
        auto [x, y] = places.front();
        places.pop();
        int distance = steps[{x, y}];
        if (make_pair(x, y) == target) part_1_res = distance;
        // Stop once the target is found and every place within 50 steps is seen
        if (part_1_res != 0 && distance > 50) break;
        for (auto [new_x, new_y] : {make_pair(x + 1, y), make_pair(x - 1, y), make_pair(x, y + 1), make_pair(x, y - 1)}) {
            if (new_x >= 0 && new_y >= 0 && !steps.count({new_x, new_y}) && is_open(new_x, new_y)) {
                steps[{new_x, new_y}] = distance + 1;
                places.push({new_x, new_y});
            }
        }
    }

    for (const auto& [place, distance] : steps) part_2_res += distance <= 50;

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
