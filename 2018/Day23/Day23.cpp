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

vector<vector<ll>> bots;

// Distance from a value to the range [low, low + size - 1]
ll axis_distance(ll value, ll low, ll size) {
    if (value < low) return low - value;
    if (value > low + size - 1) return value - (low + size - 1);
    return 0;
}

// Bots that reach at least one point of the cube
ll bots_in_range(ll x, ll y, ll z, ll size) {
    ll count = 0;
    for (auto& bot : bots) {
        if (axis_distance(bot[0], x, size) + axis_distance(bot[1], y, size) + axis_distance(bot[2], z, size) <= bot[3]) count++;
    }
    return count;
}

ll origin_distance(ll x, ll y, ll z, ll size) {
    return axis_distance(0, x, size) + axis_distance(0, y, size) + axis_distance(0, z, size);
}

int main(int argc, char** argv) {
    // e.g. "pos=<0,0,0>, r=4" -> (0, 0, 0, 4)
    for (const string& line : read_lines(argv[1])) bots.push_back(numbers_in(line));

    vector<ll> strongest = *max_element(bots.begin(), bots.end(), [](const auto& a, const auto& b) { return a[3] < b[3]; });
    int part_1_res = 0;
    for (auto& bot : bots) {
        ll distance = abs(bot[0] - strongest[0]) + abs(bot[1] - strongest[1]) + abs(bot[2] - strongest[2]);
        part_1_res += distance <= strongest[3];
    }

    // A cube big enough for everything, split in 8 again and again. The queue
    // always takes the cube that could hold the most bots, so the first single
    // point to come out is the best one
    ll largest = 0;
    for (auto& bot : bots) {
        for (ll value : bot) largest = max(largest, abs(value));
    }
    ll size = 1;
    while (size <= largest) size *= 2;
    ll corner = -size;
    size *= 2;

    typedef tuple<ll, ll, ll, ll, ll, ll> Cube;
    priority_queue<Cube, vector<Cube>, greater<Cube>> queue;
    queue.push({-bots_in_range(corner, corner, corner, size), origin_distance(corner, corner, corner, size), size, corner, corner, corner});

    ll part_2_res = 0;
    while (!queue.empty()) {
        auto [_, distance, cube_size, x, y, z] = queue.top();
        queue.pop();
        if (cube_size == 1) {
            part_2_res = distance;
            break;
        }

        ll half = cube_size / 2;
        for (ll dx : {0LL, half}) {
            for (ll dy : {0LL, half}) {
                for (ll dz : {0LL, half}) {
                    ll nx = x + dx, ny = y + dy, nz = z + dz;
                    queue.push({-bots_in_range(nx, ny, nz, half), origin_distance(nx, ny, nz, half), half, nx, ny, nz});
                }
            }
        }
    }

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
