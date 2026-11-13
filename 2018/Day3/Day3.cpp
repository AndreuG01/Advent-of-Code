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

int main(int argc, char** argv) {
    // e.g. "#123 @ 3,2: 5x4" -> (123, 3, 2, 5, 4)
    vector<vector<ll>> claims;
    for (const string& line : read_lines(argv[1])) claims.push_back(numbers_in(line));

    map<pair<ll, ll>, int> fabric;
    for (auto& claim : claims) {
        for (ll x = claim[1]; x < claim[1] + claim[3]; x++) {
            for (ll y = claim[2]; y < claim[2] + claim[4]; y++) fabric[{x, y}]++;
        }
    }

    int part_1_res = 0;
    for (auto& [_, count] : fabric) part_1_res += count >= 2;

    ll part_2_res = 0;
    for (auto& claim : claims) {
        bool intact = true;
        for (ll x = claim[1]; x < claim[1] + claim[3]; x++) {
            for (ll y = claim[2]; y < claim[2] + claim[4]; y++) intact = intact && fabric[{x, y}] == 1;
        }
        if (intact) part_2_res = claim[0];
    }

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
