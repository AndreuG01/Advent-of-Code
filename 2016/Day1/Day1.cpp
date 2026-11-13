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

int main(int argc, char** argv) {
    string file_content = read_text(argv[1]);

    int part_1_res = 0;
    int part_2_res = 0;

    // North, east, south, west: turning right moves one place forward in this list
    int directions[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};

    int x = 0, y = 0, facing = 0;
    set<pair<int, int>> visited = {{0, 0}};
    for (string instruction : split(file_content, ',')) {
        if (instruction[0] == ' ') instruction = instruction.substr(1);
        char turn = instruction[0];
        int blocks = stoi(instruction.substr(1));
        facing = (facing + (turn == 'R' ? 1 : 3)) % 4;
        // Walk block by block: part 2 also counts the corners we only pass through
        for (int i = 0; i < blocks; i++) {
            x += directions[facing][0];
            y += directions[facing][1];
            if (visited.count({x, y}) && part_2_res == 0) part_2_res = abs(x) + abs(y);
            visited.insert({x, y});
        }
    }

    part_1_res = abs(x) + abs(y);

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
