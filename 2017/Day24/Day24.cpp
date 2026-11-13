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

vector<pair<int, int>> components;
vector<bool> used;
int part_1_res = 0;
int longest = 0;
int part_2_res = 0;

void build(int port, int length, int strength) {
    part_1_res = max(part_1_res, strength);
    if (make_pair(length, strength) > make_pair(longest, part_2_res)) {
        longest = length;
        part_2_res = strength;
    }

    for (size_t i = 0; i < components.size(); i++) {
        auto [a, b] = components[i];
        if (used[i] || (port != a && port != b)) continue;
        used[i] = true;
        build(port == a ? b : a, length + 1, strength + a + b);
        used[i] = false;
    }
}

int main(int argc, char** argv) {
    for (const string& line : read_lines(argv[1])) {
        vector<string> ports = split(line, '/');
        components.push_back({stoi(ports[0]), stoi(ports[1])});
    }
    used.assign(components.size(), false);

    build(0, 0, 0);

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
