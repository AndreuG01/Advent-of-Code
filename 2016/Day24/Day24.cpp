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

vector<string> grid;

map<pair<int, int>, int> distances_from(pair<int, int> start) {
    map<pair<int, int>, int> steps = {{start, 0}};
    queue<pair<int, int>> places;
    places.push(start);
    while (!places.empty()) {
        auto [x, y] = places.front();
        places.pop();
        int distance = steps[{x, y}];
        for (pair<int, int> place : {make_pair(x + 1, y), make_pair(x - 1, y), make_pair(x, y + 1), make_pair(x, y - 1)}) {
            if (grid[place.second][place.first] != '#' && !steps.count(place)) {
                steps[place] = distance + 1;
                places.push(place);
            }
        }
    }
    return steps;
}

int main(int argc, char** argv) {
    grid = read_lines(argv[1]);

    map<char, pair<int, int>> locations;
    for (size_t y = 0; y < grid.size(); y++) {
        for (size_t x = 0; x < grid[y].size(); x++) {
            if (isdigit((unsigned char)grid[y][x])) locations[grid[y][x]] = {x, y};
        }
    }

    // Walk the maze once per location, and the rest is the travelling salesman
    // problem with only a few places
    map<pair<char, char>, int> distances;
    for (const auto& [name, position] : locations) {
        map<pair<int, int>, int> steps = distances_from(position);
        for (const auto& [other, other_position] : locations) distances[{name, other}] = steps[other_position];
    }

    string order;
    for (const auto& [name, position] : locations) {
        if (name != '0') order += name;
    }

    int part_1_res = INT32_MAX;
    int part_2_res = INT32_MAX;
    do {
        string route = "0" + order;
        int length = 0;
        for (size_t i = 0; i + 1 < route.size(); i++) length += distances[{route[i], route[i + 1]}];
        part_1_res = min(part_1_res, length);
        part_2_res = min(part_2_res, length + distances[{route.back(), '0'}]);
    } while (next_permutation(order.begin(), order.end()));

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
