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

vector<ll> target;

// Returns the highest y reached, or -1 if the probe never stops inside the target
int launch(int velocity_x, int velocity_y) {
    int x = 0, y = 0, highest = 0;
    while (x <= target[1] && y >= target[2]) {
        x += velocity_x;
        y += velocity_y;
        highest = max(highest, y);
        if (x >= target[0] && x <= target[1] && y >= target[2] && y <= target[3]) return highest;
        velocity_x = max(velocity_x - 1, 0);
        velocity_y -= 1;
    }
    return -1;
}

int main(int argc, char** argv) {
    // "target area: x=20..30, y=-10..-5"
    target = find_numbers(read_text(argv[1]));

    int part_1_res = 0;
    int part_2_res = 0;

    for (int velocity_x = 1; velocity_x <= target[1]; velocity_x++) {
        // Going up, the probe comes back to y = 0 with the same speed, so a bigger velocity_y overshoots
        for (int velocity_y = target[2]; velocity_y <= -target[2]; velocity_y++) {
            int highest = launch(velocity_x, velocity_y);
            if (highest != -1) {
                part_1_res = max(part_1_res, highest);
                part_2_res += 1;
            }
        }
    }

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
