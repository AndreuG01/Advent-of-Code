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

typedef map<char, pair<int, int>> Edges;

Edges edges_from(const vector<string>& grid, int start_x, int start_y) {
    // edges[key] = (steps to the key, doors in the way as a bit mask)
    Edges edges;
    set<pair<int, int>> seen = {{start_x, start_y}};
    deque<array<int, 4>> queue = {{start_x, start_y, 0, 0}};
    const int DX[] = {1, -1, 0, 0};
    const int DY[] = {0, 0, 1, -1};
    while (!queue.empty()) {
        auto [x, y, steps, doors] = queue.front();
        queue.pop_front();
        for (int i = 0; i < 4; i++) {
            int nx = x + DX[i], ny = y + DY[i];
            char c = grid[ny][nx];
            if (c == '#' || seen.count({nx, ny})) continue;
            seen.insert({nx, ny});
            int new_doors = doors;
            if (isupper((unsigned char)c)) new_doors |= 1 << (c - 'A');
            if (islower((unsigned char)c)) edges[c] = {steps + 1, new_doors};
            queue.push_back({nx, ny, steps + 1, new_doors});
        }
    }
    return edges;
}

int shortest_path(const vector<string>& grid) {
    // The robots are named by a digit, the keys by their letter
    map<char, Edges> edges;
    string robots;
    int all_keys = 0;
    for (size_t y = 0; y < grid.size(); y++) {
        for (size_t x = 0; x < grid[y].size(); x++) {
            char c = grid[y][x];
            if (c == '@') {
                char name = '0' + robots.size();
                robots += name;
                edges[name] = edges_from(grid, x, y);
            } else if (islower((unsigned char)c)) {
                all_keys |= 1 << (c - 'a');
                edges[c] = edges_from(grid, x, y);
            }
        }
    }

    // Dijkstra over (where every robot is, which keys we have)
    typedef tuple<int, string, int> State;
    priority_queue<State, vector<State>, greater<State>> queue;
    map<pair<string, int>, int> best;
    queue.push({0, robots, 0});
    best[{robots, 0}] = 0;
    while (!queue.empty()) {
        auto [steps, places, keys] = queue.top();
        queue.pop();
        if (keys == all_keys) return steps;
        if (steps > best[{places, keys}]) continue;
        for (size_t i = 0; i < places.size(); i++) {
            for (const auto& [key, edge] : edges[places[i]]) {
                int bit = 1 << (key - 'a');
                if ((keys & bit) || (edge.second & ~keys)) continue;
                string new_places = places;
                new_places[i] = key;
                pair<string, int> state = {new_places, keys | bit};
                int total = steps + edge.first;
                auto found = best.find(state);
                if (found == best.end() || total < found->second) {
                    best[state] = total;
                    queue.push({total, new_places, keys | bit});
                }
            }
        }
    }
    return 0;
}

int main(int argc, char** argv) {
    vector<string> grid = read_lines(argv[1]);
    int part_1_res = shortest_path(grid);
    int part_2_res = 0;

    // Part 2 splits the entrance in four, if the 3x3 around it is open
    int entrances = 0, x = 0, y = 0;
    for (size_t row = 0; row < grid.size(); row++) {
        for (size_t column = 0; column < grid[row].size(); column++) {
            if (grid[row][column] == '@') {
                entrances++;
                if (entrances == 1) {
                    x = column;
                    y = row;
                }
            }
        }
    }
    int open_around = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) open_around += grid[y + dy][x + dx] == '.';
    }
    if (entrances == 1 && open_around == 8) {
        for (int dy = -1; dy <= 1; dy++) {
            for (int dx = -1; dx <= 1; dx++) grid[y + dy][x + dx] = dx != 0 && dy != 0 ? '@' : '#';
        }
        part_2_res = shortest_path(grid);
    }

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
