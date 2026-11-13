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

vector<int> numbers_in(const string& line) {
    vector<int> numbers;
    size_t i = 0;
    while (i < line.size()) {
        if (isdigit((unsigned char)line[i])) {
            size_t end = i;
            while (end < line.size() && isdigit((unsigned char)line[end])) end++;
            numbers.push_back(stoi(line.substr(i, end - i)));
            i = end;
        } else {
            i++;
        }
    }
    return numbers;
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    int part_1_res = 0;
    int part_2_res = 0;

    // nodes[{x, y}] = {size, used}
    map<pair<int, int>, pair<int, int>> nodes;
    for (const string& line : file_content) {
        if (line.rfind("/dev", 0) == 0) {
            // e.g. "/dev/grid/node-x0-y0   10T    8T     2T   80%"
            vector<int> numbers = numbers_in(line);
            nodes[{numbers[0], numbers[1]}] = {numbers[2], numbers[3]};
        }
    }

    for (const auto& [a, node_a] : nodes) {
        for (const auto& [b, node_b] : nodes) {
            if (a != b && node_a.second != 0 && node_a.second <= node_b.first - node_b.second) part_1_res += 1;
        }
    }

    // Part 2: there's only one empty node, and data can only move into it, so moving
    // data is the same as moving the hole. Nodes with more data than the hole's size
    // never fit anywhere: they are walls
    pair<int, int> empty;
    pair<int, int> goal = {0, 0};
    for (const auto& [position, node] : nodes) {
        if (node.second == 0) empty = position;
        if (position.second == 0) goal.first = max(goal.first, position.first);
    }
    int hole_size = nodes[empty].first;

    typedef pair<pair<int, int>, pair<int, int>> State;
    set<State> seen = {{empty, goal}};
    queue<tuple<pair<int, int>, pair<int, int>, int>> states;
    states.push({empty, goal, 0});
    while (!states.empty()) {
        auto [hole, data, steps] = states.front();
        states.pop();
        if (data == make_pair(0, 0)) {
            part_2_res = steps;
            break;
        }
        auto [x, y] = hole;
        for (pair<int, int> next_hole : {make_pair(x + 1, y), make_pair(x - 1, y), make_pair(x, y + 1), make_pair(x, y - 1)}) {
            if (nodes.count(next_hole) && nodes[next_hole].second <= hole_size) {
                // The data of the next node goes to the hole: if it's the goal data, it moves too
                pair<int, int> new_data = next_hole == data ? hole : data;
                if (seen.insert({next_hole, new_data}).second) states.push({next_hole, new_data, steps + 1});
            }
        }
    }

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
