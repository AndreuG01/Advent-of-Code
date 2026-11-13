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

ll depth, target_x, target_y;
map<pair<ll, ll>, ll> erosion_levels;

ll erosion(ll x, ll y) {
    auto known = erosion_levels.find({x, y});
    if (known != erosion_levels.end()) return known->second;

    ll geologic;
    if ((x == 0 && y == 0) || (x == target_x && y == target_y)) {
        geologic = 0;
    } else if (y == 0) {
        geologic = x * 16807;
    } else if (x == 0) {
        geologic = y * 48271;
    } else {
        geologic = erosion(x - 1, y) * erosion(x, y - 1);
    }
    return erosion_levels[{x, y}] = (geologic + depth) % 20183;
}

ll region(ll x, ll y) {
    return erosion(x, y) % 3;
}

int main(int argc, char** argv) {
    vector<ll> numbers = numbers_in(read_text(argv[1]));
    depth = numbers[0];
    target_x = numbers[1];
    target_y = numbers[2];

    // Each region type forbids the tool with its same number
    const ll TORCH = 1;

    // Build the map row by row, so the recursion above stays shallow
    ll part_1_res = 0;
    for (ll y = 0; y <= target_y; y++) {
        for (ll x = 0; x <= target_x; x++) part_1_res += region(x, y);
    }

    // Dijkstra over (x, y, tool)
    typedef tuple<ll, ll, ll> State;
    typedef pair<ll, State> Entry;
    State start = {0, 0, TORCH};
    map<State, ll> times = {{start, 0}};
    priority_queue<Entry, vector<Entry>, greater<Entry>> queue;
    queue.push({0, start});

    ll part_2_res = 0;
    while (!queue.empty()) {
        auto [time, state] = queue.top();
        queue.pop();
        if (state == State{target_x, target_y, TORCH}) {
            part_2_res = time;
            break;
        }
        if (time > times[state]) continue;

        auto [x, y, tool] = state;
        vector<Entry> moves;
        // Change to the other tool allowed here
        moves.push_back({time + 7, {x, y, 3 - region(x, y) - tool}});

        const ll around[4][2] = {{x + 1, y}, {x - 1, y}, {x, y + 1}, {x, y - 1}};
        for (auto& next : around) {
            if (next[0] >= 0 && next[1] >= 0 && region(next[0], next[1]) != tool) {
                moves.push_back({time + 1, {next[0], next[1], tool}});
            }
        }

        for (auto& [new_time, new_state] : moves) {
            auto known = times.find(new_state);
            if (known == times.end() || new_time < known->second) {
                times[new_state] = new_time;
                queue.push({new_time, new_state});
            }
        }
    }

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
