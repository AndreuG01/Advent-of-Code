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

int distance(int q, int r) {
    return (abs(q) + abs(r) + abs(q + r)) / 2;
}

int main(int argc, char** argv) {
    string file_content = read_text(argv[1]);

    int part_2_res = 0;

    // Axial coordinates for a hex grid
    map<string, pair<int, int>> moves = {
        {"n", {0, -1}}, {"ne", {1, -1}}, {"se", {1, 0}}, {"s", {0, 1}}, {"sw", {-1, 1}}, {"nw", {-1, 0}},
    };

    int q = 0, r = 0;
    for (const string& step : split(file_content, ',')) {
        q += moves[step].first;
        r += moves[step].second;
        part_2_res = max(part_2_res, distance(q, r));
    }
    int part_1_res = distance(q, r);

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
