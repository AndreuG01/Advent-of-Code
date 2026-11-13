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

void step_axis(vector<ll>& position, vector<ll>& velocity) {
    for (size_t i = 0; i < position.size(); i++) {
        for (size_t j = 0; j < position.size(); j++) {
            if (position[i] < position[j]) velocity[i]++;
            else if (position[i] > position[j]) velocity[i]--;
        }
    }
    for (size_t i = 0; i < position.size(); i++) position[i] += velocity[i];
}

ll axis_period(const vector<array<ll, 3>>& positions, int axis) {
    // Every step can be undone, so the first repeated state is the initial one
    vector<ll> position;
    for (const auto& moon : positions) position.push_back(moon[axis]);
    vector<ll> velocity(position.size(), 0);
    vector<ll> start = position;
    vector<ll> stopped = velocity;
    ll steps = 0;
    while (true) {
        step_axis(position, velocity);
        steps++;
        if (position == start && velocity == stopped) return steps;
    }
}

int main(int argc, char** argv) {
    vector<array<ll, 3>> positions;
    regex number("-?\\d+");
    for (const string& line : read_lines(argv[1])) {
        array<ll, 3> moon;
        int axis = 0;
        for (sregex_iterator it(line.begin(), line.end(), number), end; it != end; ++it) moon[axis++] = stoll(it->str());
        positions.push_back(moon);
    }

    // The axes don't depend on each other
    vector<array<ll, 3>> moved = positions;
    vector<array<ll, 3>> velocities(positions.size(), {0, 0, 0});
    for (int axis = 0; axis < 3; axis++) {
        vector<ll> position, velocity(positions.size(), 0);
        for (const auto& moon : moved) position.push_back(moon[axis]);
        for (int i = 0; i < 1000; i++) step_axis(position, velocity);
        for (size_t i = 0; i < moved.size(); i++) {
            moved[i][axis] = position[i];
            velocities[i][axis] = velocity[i];
        }
    }
    ll part_1_res = 0;
    for (size_t i = 0; i < moved.size(); i++) {
        ll potential = 0, kinetic = 0;
        for (int axis = 0; axis < 3; axis++) {
            potential += abs(moved[i][axis]);
            kinetic += abs(velocities[i][axis]);
        }
        part_1_res += potential * kinetic;
    }

    ll part_2_res = 1;
    for (int axis = 0; axis < 3; axis++) part_2_res = lcm(part_2_res, axis_period(positions, axis));

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
