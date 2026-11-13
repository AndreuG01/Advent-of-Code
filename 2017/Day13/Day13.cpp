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

vector<pair<int, int>> layers;

bool caught(int depth, int scan_range, int delay) {
    // A scanner is back at the top every 2 * (range - 1) picoseconds
    return (depth + delay) % (2 * (scan_range - 1)) == 0;
}

bool caught_anywhere(int delay) {
    for (const auto& [depth, scan_range] : layers) {
        if (caught(depth, scan_range, delay)) return true;
    }
    return false;
}

int main(int argc, char** argv) {
    for (const string& line : read_lines(argv[1])) {
        vector<string> parts = split(line);
        layers.push_back({stoi(parts[0]), stoi(parts[1])});  // stoi stops at the ':'
    }

    int part_1_res = 0;
    int part_2_res = 0;

    for (const auto& [depth, scan_range] : layers) {
        if (caught(depth, scan_range, 0)) part_1_res += depth * scan_range;
    }

    while (caught_anywhere(part_2_res)) part_2_res++;

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
