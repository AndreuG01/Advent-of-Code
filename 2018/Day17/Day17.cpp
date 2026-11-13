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

// '#' clay, '|' water passing through, '~' water at rest
map<pair<int, int>, char> ground;

char at(int x, int y) {
    auto cell = ground.find({x, y});
    return cell == ground.end() ? ' ' : cell->second;
}

bool solid(int x, int y) {
    char cell = at(x, y);
    return cell == '#' || cell == '~';
}

// Walk sideways on top of something solid.
// Returns the last x reached and whether a wall stopped the water
pair<int, bool> spread(int x, int y, int step) {
    while (true) {
        if (at(x + step, y) == '#') return {x, true};
        x += step;
        if (!solid(x, y + 1)) return {x, false};
    }
}

int main(int argc, char** argv) {
    for (const string& line : read_lines(argv[1])) {
        vector<ll> numbers = numbers_in(line);
        for (int other = numbers[1]; other <= numbers[2]; other++) {
            if (line[0] == 'x') {
                ground[{(int)numbers[0], other}] = '#';
            } else {
                ground[{other, (int)numbers[0]}] = '#';
            }
        }
    }

    int min_y = INT32_MAX, max_y = INT32_MIN;
    for (auto& [pos, _] : ground) {
        min_y = min(min_y, pos.second);
        max_y = max(max_y, pos.second);
    }

    vector<pair<int, int>> sources = {{500, 0}};
    while (!sources.empty()) {
        auto [x, y] = sources.back();
        sources.pop_back();

        // Fall until landing on something, or leaving the map
        while (y < max_y && !solid(x, y + 1) && at(x, y + 1) != '|') {
            y++;
            ground[{x, y}] = '|';
        }
        if (y >= max_y || at(x, y + 1) == '|') continue;

        // Fill row by row until the water finds a way out
        int left, right;
        bool left_wall, right_wall;
        while (true) {
            tie(left, left_wall) = spread(x, y, -1);
            tie(right, right_wall) = spread(x, y, 1);
            char fill = left_wall && right_wall ? '~' : '|';
            for (int column = left; column <= right; column++) ground[{column, y}] = fill;
            if (fill == '|') break;
            y--;
        }

        if (!left_wall) sources.push_back({left, y});
        if (!right_wall) sources.push_back({right, y});
    }

    int part_1_res = 0, part_2_res = 0;
    for (auto& [pos, cell] : ground) {
        if (min_y <= pos.second && pos.second <= max_y) {
            part_1_res += cell == '|' || cell == '~';
            part_2_res += cell == '~';
        }
    }

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
