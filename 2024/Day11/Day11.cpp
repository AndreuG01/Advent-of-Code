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

map<pair<ll, int>, ll> all_splits;  // (x, y) = num_stones --> num_stones generated if stone with id x is splitted y times

ll recursive_solve(ll stone, int num_times) {
    auto found = all_splits.find({stone, num_times});
    if (found != all_splits.end()) return found->second;

    string digits = to_string(stone);
    ll res;
    if (num_times == 0) {
        res = 1;
    } else if (stone == 0) {
        res = recursive_solve(1, num_times - 1);
    } else if (digits.size() % 2 == 0) {
        size_t half = digits.size() / 2;
        res = recursive_solve(stoll(digits.substr(0, half)), num_times - 1) + recursive_solve(stoll(digits.substr(half)), num_times - 1);
    } else {
        res = recursive_solve(stone * 2024, num_times - 1);
    }

    all_splits[{stone, num_times}] = res;
    return res;
}

int main(int argc, char** argv) {
    string file_content = read_text(argv[1]);

    ll part_1_res = 0;
    ll part_2_res = 0;
    for (const string& stone : split(file_content)) {
        part_1_res += recursive_solve(stoll(stone), 25);
        part_2_res += recursive_solve(stoll(stone), 75);
    }

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
