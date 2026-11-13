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

// Each letter is 6 wide and 10 tall, one row after the other
const map<string, char> FONT = {
    {"..##.. .#..#. #....# #....# #....# ###### #....# #....# #....# #....#", 'A'},
    {"#####. #....# #....# #....# #####. #....# #....# #....# #....# #####.", 'B'},
    {".####. #....# #..... #..... #..... #..... #..... #..... #....# .####.", 'C'},
    {"###### #..... #..... #..... #####. #..... #..... #..... #..... ######", 'E'},
    {"###### #..... #..... #..... #####. #..... #..... #..... #..... #.....", 'F'},
    {".####. #....# #..... #..... #..... #..### #....# #....# #...## .###.#", 'G'},
    {"#....# #....# #....# #....# ###### #....# #....# #....# #....# #....#", 'H'},
    {"...### ....#. ....#. ....#. ....#. ....#. ....#. #...#. #...#. .###..", 'J'},
    {"#....# #...#. #..#.. #.#... ##.... ##.... #.#... #..#.. #...#. #....#", 'K'},
    {"#..... #..... #..... #..... #..... #..... #..... #..... #..... ######", 'L'},
    {"#....# ##...# ##...# #.#..# #.#..# #..#.# #..#.# #...## #...## #....#", 'N'},
    {"#####. #....# #....# #....# #####. #..... #..... #..... #..... #.....", 'P'},
    {"#####. #....# #....# #....# #####. #..#.. #...#. #...#. #....# #....#", 'R'},
    {"#....# #....# .#..#. .#..#. ..##.. ..##.. .#..#. .#..#. #....# #....#", 'X'},
    {"###### .....# .....# ....#. ...#.. ..#... .#.... #..... #..... ######", 'Z'},
};

vector<vector<ll>> points;

ll height_at(ll second) {
    ll low = INT64_MAX, high = INT64_MIN;
    for (auto& point : points) {
        ll y = point[1] + point[3] * second;
        low = min(low, y);
        high = max(high, y);
    }
    return high - low;
}

int main(int argc, char** argv) {
    // e.g. "position=< 9,  1> velocity=< 0,  2>"
    for (const string& line : read_lines(argv[1])) points.push_back(numbers_in(line));

    // The points come together and then spread again: the message is at the smallest height
    ll second = 0;
    while (height_at(second + 1) < height_at(second)) second++;

    set<pair<ll, ll>> stars;
    ll min_x = INT64_MAX, max_x = INT64_MIN, min_y = INT64_MAX, max_y = INT64_MIN;
    for (auto& point : points) {
        ll x = point[0] + point[2] * second, y = point[1] + point[3] * second;
        stars.insert({x, y});
        min_x = min(min_x, x);
        max_x = max(max_x, x);
        min_y = min(min_y, y);
        max_y = max(max_y, y);
    }

    // Letters are 6 wide with 2 columns between them
    string message;
    for (ll left = min_x; left <= max_x; left += 8) {
        string rows;
        for (ll y = min_y; y <= max_y; y++) {
            if (y > min_y) rows += ' ';
            for (ll x = left; x < left + 6; x++) rows += stars.count({x, y}) ? '#' : '.';
        }
        auto letter = FONT.find(rows);
        message += letter != FONT.end() ? letter->second : '?';
    }

    cout << "Part 1 res: " << message << endl;
    cout << "Part 2 res: " << second << endl;
}
