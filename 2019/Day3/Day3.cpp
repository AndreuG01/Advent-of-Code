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

map<pair<int, int>, int> wire_points(const string& path) {
    // points[{x, y}] = the steps needed to reach that point for the first time
    map<pair<int, int>, int> points;
    int x = 0, y = 0, steps = 0;
    for (const string& move : split(path, ',')) {
        int dx = move[0] == 'R' ? 1 : move[0] == 'L' ? -1 : 0;
        int dy = move[0] == 'U' ? 1 : move[0] == 'D' ? -1 : 0;
        int length = stoi(move.substr(1));
        for (int i = 0; i < length; i++) {
            x += dx;
            y += dy;
            steps++;
            points.insert({{x, y}, steps});
        }
    }
    return points;
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);
    map<pair<int, int>, int> first = wire_points(file_content[0]);
    map<pair<int, int>, int> second = wire_points(file_content[1]);

    int part_1_res = INT32_MAX;
    int part_2_res = INT32_MAX;
    for (const auto& [point, steps] : first) {
        auto other = second.find(point);
        if (other == second.end()) continue;
        part_1_res = min(part_1_res, abs(point.first) + abs(point.second));
        part_2_res = min(part_2_res, steps + other->second);
    }

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
