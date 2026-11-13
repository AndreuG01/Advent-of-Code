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

ll first_time(const vector<pair<int, int>>& discs) {
    ll time = 0;
    ll step = 1;
    for (size_t i = 0; i < discs.size(); i++) {
        auto [positions, start] = discs[i];
        // The capsule reaches disc i at time + i + 1. Moving by the product of the
        // sizes of the discs already solved keeps those at position 0
        while ((start + time + (ll)i + 1) % positions != 0) time += step;
        step *= positions;
    }
    return time;
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    vector<pair<int, int>> discs;
    for (const string& line : file_content) {
        // e.g. "Disc #1 has 5 positions; at time=0, it is at position 4."
        vector<string> words = split(line);
        discs.push_back({stoi(words[3]), stoi(words[11])});
    }

    cout << "Part 1 res: " << first_time(discs) << '\n';
    discs.push_back({11, 0});
    cout << "Part 2 res: " << first_time(discs) << '\n';
}
