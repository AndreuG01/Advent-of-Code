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

enum State { CLEAN, WEAKENED, INFECTED, FLAGGED };

int main(int argc, char** argv) {
    vector<string> lines = read_lines(argv[1]);

    int part_1_res = 0;
    int part_2_res = 0;

    set<pair<int, int>> infected;
    for (size_t row = 0; row < lines.size(); row++) {
        for (size_t col = 0; col < lines[row].size(); col++) {
            if (lines[row][col] == '#') infected.insert({row, col});
        }
    }
    set<pair<int, int>> first_infected = infected;

    int start_row = lines.size() / 2, start_col = lines[0].size() / 2;
    int row = start_row, col = start_col, d_row = -1, d_col = 0;
    for (int burst = 0; burst < 10000; burst++) {
        int old_row = d_row;
        if (infected.count({row, col})) {
            d_row = d_col;  // right
            d_col = -old_row;
            infected.erase({row, col});
        } else {
            d_row = -d_col;  // left
            d_col = old_row;
            infected.insert({row, col});
            part_1_res++;
        }
        row += d_row;
        col += d_col;
    }

    // Part 2: nodes go clean -> weakened -> infected -> flagged -> clean
    map<pair<int, int>, int> nodes;
    for (const auto& node : first_infected) nodes[node] = INFECTED;
    row = start_row, col = start_col, d_row = -1, d_col = 0;
    for (int burst = 0; burst < 10000000; burst++) {
        int& state = nodes[{row, col}];
        int old_row = d_row;
        if (state == CLEAN) {
            d_row = -d_col;  // left
            d_col = old_row;
        } else if (state == INFECTED) {
            d_row = d_col;  // right
            d_col = -old_row;
        } else if (state == FLAGGED) {
            d_row = -d_row;  // back
            d_col = -d_col;
        } else {
            part_2_res++;  // a weakened node becomes infected
        }
        state = (state + 1) % 4;
        row += d_row;
        col += d_col;
    }

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
