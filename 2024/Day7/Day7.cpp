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

ll concatenate(ll a, ll b) {
    ll shift = 1;
    while (shift <= b) shift *= 10;
    return a * shift + b;
}

// No operation makes the value smaller, so stop as soon as it passes the target
bool better_alternative(ll target, const vector<ll>& values, size_t idx, ll current, bool extra_op) {
    if (current > target) return false;
    if (idx == values.size()) return current == target;
    if (better_alternative(target, values, idx + 1, current + values[idx], extra_op)) return true;
    if (better_alternative(target, values, idx + 1, current * values[idx], extra_op)) return true;
    if (extra_op && better_alternative(target, values, idx + 1, concatenate(current, values[idx]), extra_op)) return true;
    return false;
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    ll part_1_res = 0;
    ll part_2_res = 0;
    for (const string& line : file_content) {
        vector<string> parts = split(line, ':');
        ll target = stoll(parts[0]);
        vector<ll> vals;
        for (const string& num : split(parts[1].substr(1))) vals.push_back(stoll(num));
        if (better_alternative(target, vals, 1, vals[0], false)) part_1_res += target;
        if (better_alternative(target, vals, 1, vals[0], true)) part_2_res += target;
    }

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
