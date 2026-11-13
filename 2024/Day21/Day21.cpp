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

typedef map<char, pair<int, int>> Keypad;

// (row, col) of every button; ' ' marks the gap the arms must never point at
Keypad numeric_keypad = {
    {'7', {0, 0}}, {'8', {0, 1}}, {'9', {0, 2}},
    {'4', {1, 0}}, {'5', {1, 1}}, {'6', {1, 2}},
    {'1', {2, 0}}, {'2', {2, 1}}, {'3', {2, 2}},
    {' ', {3, 0}}, {'0', {3, 1}}, {'A', {3, 2}},
};
Keypad directional_keypad = {
    {' ', {0, 0}}, {'^', {0, 1}}, {'A', {0, 2}},
    {'<', {1, 0}}, {'v', {1, 1}}, {'>', {1, 2}},
};

vector<string> candidate_moves(Keypad& keypad, char start, char end) {
    // Changing direction as few times as possible is always best, so only try
    // all horizontal moves then all vertical ones, or the other way round,
    // skipping whichever order would sweep the arm over the gap
    auto [r1, c1] = keypad[start];
    auto [r2, c2] = keypad[end];
    string horizontal(abs(c2 - c1), c2 > c1 ? '>' : '<');
    string vertical(abs(r2 - r1), r2 > r1 ? 'v' : '^');
    pair<int, int> gap = keypad[' '];

    vector<string> moves;
    if (make_pair(r1, c2) != gap) moves.push_back(horizontal + vertical + "A");
    if (make_pair(r2, c1) != gap) moves.push_back(vertical + horizontal + "A");
    return moves;
}

map<pair<string, int>, ll> cache;

// Fewest presses on my own keypad needed for the robot `robots` levels away to
// type `sequence`. Every arm starts on A and goes back to A after each press it
// makes, so each move can be solved independently.
ll presses(const string& sequence, int robots, bool numeric = false) {
    if (robots == 0) return sequence.size();
    if (!numeric && cache.count({sequence, robots})) return cache[{sequence, robots}];

    Keypad& keypad = numeric ? numeric_keypad : directional_keypad;
    ll total = 0;
    char start = 'A';
    for (char end : sequence) {
        ll best = INT64_MAX;
        for (const string& moves : candidate_moves(keypad, start, end)) best = min(best, presses(moves, robots - 1));
        total += best;
        start = end;
    }
    if (!numeric) cache[{sequence, robots}] = total;
    return total;
}

ll total_complexity(const vector<string>& codes, int robots) {
    ll total = 0;
    for (const string& code : codes) {
        total += presses(code, robots, true) * stoll(code.substr(0, code.size() - 1));
    }
    return total;
}

int main(int argc, char** argv) {
    vector<string> codes = read_lines(argv[1]);

    // The robot at the door plus the two robots on directional keypads
    cout << "Part 1 res: " << total_complexity(codes, 3) << '\n';
    // Part 2: the robot at the door plus 25 robots on directional keypads
    cout << "Part 2 res: " << total_complexity(codes, 26) << '\n';
}
