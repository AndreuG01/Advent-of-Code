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
    vector<string> file_content = read_lines(argv[1]);
    file_content.push_back("");

    vector<vector<int>> locks, keys;
    vector<string> schematic;
    int space = 0;
    for (const string& line : file_content) {
        if (!line.empty()) {
            schematic.push_back(line);
            continue;
        }
        // Height of each column, not counting the full row at the top (locks) or
        // at the bottom (keys)
        vector<int> heights(schematic[0].size(), -1);
        for (const string& row : schematic) {
            for (size_t col = 0; col < row.size(); col++) {
                if (row[col] == '#') heights[col]++;
            }
        }
        if (schematic[0][0] == '#') locks.push_back(heights);
        else keys.push_back(heights);
        // The space a pin and a key can share is everything between the top and bottom rows
        space = schematic.size() - 2;
        schematic.clear();
    }

    int part_1_res = 0;
    for (const vector<int>& lock : locks) {
        for (const vector<int>& key : keys) {
            bool fits = true;
            for (size_t col = 0; col < lock.size(); col++) {
                if (lock[col] + key[col] > space) fits = false;
            }
            if (fits) part_1_res++;
        }
    }

    cout << "Part 1 res: " << part_1_res << '\n';
}
