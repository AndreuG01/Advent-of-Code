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

struct Cuboid {
    int x1, x2, y1, y2, z1, z2;
    int sign;

    ll volume() const {
        return sign * (ll)(x2 - x1 + 1) * (y2 - y1 + 1) * (z2 - z1 + 1);
    }

    bool is_small() const {
        return x1 >= -50 && x2 <= 50 && y1 >= -50 && y2 <= 50 && z1 >= -50 && z2 <= 50;
    }

    // The overlap with other, with the opposite sign of this one, if they touch
    bool overlap(const Cuboid& other, Cuboid& common) const {
        common = {max(x1, other.x1), min(x2, other.x2), max(y1, other.y1), min(y2, other.y2), max(z1, other.z1), min(z2, other.z2), -sign};
        return common.x1 <= common.x2 && common.y1 <= common.y2 && common.z1 <= common.z2;
    }
};

ll reboot(const vector<string>& file_content, bool only_small) {
    // Every step cancels what it overlaps by adding the overlap with the opposite sign.
    // The cubes that are on is then the sum of all the signed volumes.
    vector<Cuboid> cuboids;
    for (const string& line : file_content) {
        vector<ll> n = find_numbers(line);
        Cuboid step = {(int)n[0], (int)n[1], (int)n[2], (int)n[3], (int)n[4], (int)n[5], 1};
        if (only_small && !step.is_small()) continue;

        vector<Cuboid> added;
        for (const Cuboid& cuboid : cuboids) {
            Cuboid common;
            if (cuboid.overlap(step, common)) added.push_back(common);
        }
        if (line.rfind("on", 0) == 0) added.push_back(step);
        cuboids.insert(cuboids.end(), added.begin(), added.end());
    }

    ll total = 0;
    for (const Cuboid& cuboid : cuboids) total += cuboid.volume();
    return total;
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    ll part_1_res = reboot(file_content, true);
    ll part_2_res = reboot(file_content, false);

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
