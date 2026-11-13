#include <algorithm>
#include <array>
#include <cstdint>
#include <cmath>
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

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    ll part_1_res = 0;
    ll part_2_res = 0;

    // The example uses a smaller range of addresses
    ll max_ip = string(argv[1]).find("example") != string::npos ? 9 : 4294967295LL;

    vector<pair<ll, ll>> ranges;
    for (const string& line : file_content) {
        vector<string> parts = split(line, '-');
        ranges.push_back({stoll(parts[0]), stoll(parts[1])});
    }
    sort(ranges.begin(), ranges.end());

    ll lowest = -1;
    ll next_free = 0;  // lowest address not blocked by the ranges seen so far
    for (const auto& [start, end] : ranges) {
        if (start > next_free) {
            if (lowest == -1) lowest = next_free;
            part_2_res += start - next_free;
        }
        next_free = max(next_free, end + 1);
    }

    part_2_res += max(0LL, max_ip + 1 - next_free);
    part_1_res = lowest == -1 ? next_free : lowest;

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
