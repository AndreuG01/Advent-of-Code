#include <algorithm>
#include <array>
#include <cctype>
#include <cstdint>
#include <deque>
#include <fstream>
#include <functional>
#include <iostream>
#include <map>
#include <numeric>
#include <queue>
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

// Every integer in a line, with its sign when it has one
vector<ll> numbers_in(const string& line) {
    vector<ll> numbers;
    size_t i = 0;
    while (i < line.size()) {
        bool negative = line[i] == '-' && i + 1 < line.size() && isdigit((unsigned char)line[i + 1]);
        if (isdigit((unsigned char)line[i]) || negative) {
            size_t end = i + (negative ? 1 : 0);
            ll value = 0;
            while (end < line.size() && isdigit((unsigned char)line[end])) value = value * 10 + (line[end++] - '0');
            numbers.push_back(negative ? -value : value);
            i = end;
        } else {
            i++;
        }
    }
    return numbers;
}

int main(int argc, char** argv) {
    string file_content = read_text(argv[1]);

    // Walk the regex once. distances[room] = fewest doors from the start
    map<pair<int, int>, int> distances = {{{0, 0}, 0}};
    vector<pair<int, int>> positions;  // where each open group started
    int x = 0, y = 0;
    for (size_t i = 1; i + 1 < file_content.size(); i++) {
        char c = file_content[i];
        if (c == '(') {
            positions.push_back({x, y});
        } else if (c == ')') {
            tie(x, y) = positions.back();
            positions.pop_back();
        } else if (c == '|') {
            tie(x, y) = positions.back();
        } else {
            int doors = distances[{x, y}] + 1;
            x += c == 'E' ? 1 : c == 'W' ? -1 : 0;
            y += c == 'S' ? 1 : c == 'N' ? -1 : 0;
            auto room = distances.find({x, y});
            if (room == distances.end()) {
                distances[{x, y}] = doors;
            } else {
                room->second = min(room->second, doors);
            }
        }
    }

    int part_1_res = 0, part_2_res = 0;
    for (auto& [_, doors] : distances) {
        part_1_res = max(part_1_res, doors);
        part_2_res += doors >= 1000;
    }

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
