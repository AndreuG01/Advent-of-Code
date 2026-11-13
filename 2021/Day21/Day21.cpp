#include <algorithm>
#include <array>
#include <cctype>
#include <cstdlib>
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
#include <unordered_map>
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

vector<ll> find_numbers(const string& s) {
    // Every integer in the text, with its sign
    vector<ll> numbers;
    size_t i = 0;
    while (i < s.size()) {
        bool negative = s[i] == '-' && i + 1 < s.size() && isdigit((unsigned char)s[i + 1]);
        if (negative || isdigit((unsigned char)s[i])) {
            size_t used;
            numbers.push_back(stoll(s.substr(i), &used));
            i += used;
        } else {
            i += 1;
        }
    }
    return numbers;
}

// How many of the 27 ways of rolling three times give each total, starting at total 3
const int ROLL_WAYS[7] = {1, 3, 6, 7, 6, 3, 1};

map<array<int, 4>, pair<ll, ll>> cache_wins;

// Returns the universes won by {the player about to move, the other player}
pair<ll, ll> count_wins(int position, int score, int other_position, int other_score) {
    array<int, 4> key = {position, score, other_position, other_score};
    auto cached = cache_wins.find(key);
    if (cached != cache_wins.end()) return cached->second;

    pair<ll, ll> wins = {0, 0};
    for (int i = 0; i < 7; i++) {
        int new_position = (position + i + 3) % 10;
        int new_score = score + new_position + 1;
        if (new_score >= 21) {
            wins.first += ROLL_WAYS[i];
        } else {
            auto [next_other, next_wins] = count_wins(other_position, other_score, new_position, new_score);
            wins.first += ROLL_WAYS[i] * next_wins;
            wins.second += ROLL_WAYS[i] * next_other;
        }
    }
    cache_wins[key] = wins;
    return wins;
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    // From 0 to 9, so it can wrap with %
    int start[2];
    for (int i = 0; i < 2; i++) start[i] = stoi(file_content[i].substr(file_content[i].find(": ") + 2)) - 1;

    int positions[2] = {start[0], start[1]};
    int scores[2] = {0, 0};
    int rolls = 0;
    int player = 0;
    ll part_1_res = 0;
    while (true) {
        int total = 0;
        for (int i = 0; i < 3; i++) {
            total += rolls % 100 + 1;
            rolls += 1;
        }
        positions[player] = (positions[player] + total) % 10;
        scores[player] += positions[player] + 1;
        if (scores[player] >= 1000) {
            part_1_res = (ll)scores[1 - player] * rolls;
            break;
        }
        player = 1 - player;
    }

    auto [wins, other_wins] = count_wins(start[0], 0, start[1], 0);
    ll part_2_res = max(wins, other_wins);

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
