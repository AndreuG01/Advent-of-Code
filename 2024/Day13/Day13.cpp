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

// Number of presses of each button, or (0, 0) if the prize can't be reached with whole presses
pair<ll, ll> solve(ll a1, ll b1, ll a2, ll b2, ll A, ll B) {
    ll top = b1 * B - b2 * A;
    ll bottom = b1 * a2 - b2 * a1;
    if (top % bottom != 0) return {0, 0};
    ll x = top / bottom;
    if ((A - a1 * x) % b1 != 0) return {0, 0};
    return {x, (A - a1 * x) / b1};
}

// The number after the first '+' or '=' found from position start, moving start past it
ll read_value(const string& line, size_t& start) {
    start = line.find_first_of("+=", start) + 1;
    size_t length;
    ll value = stoll(line.substr(start), &length);
    start += length;
    return value;
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    ll part_1_res = 0;
    ll part_2_res = 0;
    for (size_t i = 0; i + 2 < file_content.size(); i += 4) {
        size_t pos = 0;
        ll a1 = read_value(file_content[i], pos), a2 = read_value(file_content[i], pos);
        pos = 0;
        ll b1 = read_value(file_content[i + 1], pos), b2 = read_value(file_content[i + 1], pos);
        pos = 0;
        ll A = read_value(file_content[i + 2], pos), B = read_value(file_content[i + 2], pos);

        auto [x, y] = solve(a1, b1, a2, b2, A, B);
        part_1_res += x * 3 + y;
        auto [new_x, new_y] = solve(a1, b1, a2, b2, A + 10000000000000, B + 10000000000000);
        part_2_res += new_x * 3 + new_y;
    }

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
