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

int height, width;

vector<string> next_minute(const vector<string>& area) {
    vector<string> new_area = area;
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int trees = 0, yards = 0;
            for (int j = max(y - 1, 0); j < min(y + 2, height); j++) {
                for (int i = max(x - 1, 0); i < min(x + 2, width); i++) {
                    if (i == x && j == y) continue;
                    trees += area[j][i] == '|';
                    yards += area[j][i] == '#';
                }
            }
            char acre = area[y][x];
            if (acre == '.' && trees >= 3) {
                acre = '|';
            } else if (acre == '|' && yards >= 3) {
                acre = '#';
            } else if (acre == '#' && !(yards >= 1 && trees >= 1)) {
                acre = '.';
            }
            new_area[y][x] = acre;
        }
    }
    return new_area;
}

int resource_value(const vector<string>& area) {
    int trees = 0, yards = 0;
    for (const string& row : area) {
        trees += count(row.begin(), row.end(), '|');
        yards += count(row.begin(), row.end(), '#');
    }
    return trees * yards;
}

int main(int argc, char** argv) {
    vector<string> area = read_lines(argv[1]);
    height = area.size();
    width = area[0].size();

    const int MINUTES = 1000000000;

    // The area ends up repeating, so the far future is somewhere in the loop
    map<vector<string>, int> seen;
    vector<vector<string>> history;
    int minute = 0;
    while (!seen.count(area)) {
        seen[area] = minute;
        history.push_back(area);
        area = next_minute(area);
        minute++;
    }

    int loop_start = seen[area];
    int loop_length = minute - loop_start;

    cout << "Part 1 res: " << resource_value(history[10]) << endl;
    cout << "Part 2 res: " << resource_value(history[loop_start + (MINUTES - loop_start) % loop_length]) << endl;
}
