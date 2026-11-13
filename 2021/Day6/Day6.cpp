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

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    // Fish with the same timer behave the same, so only count how many there are
    array<ll, 9> fish_per_timer = {};
    for (const string& number : split(file_content[0], ',')) fish_per_timer[stoi(number)] += 1;

    ll part_1_res = 0;
    ll part_2_res = 0;

    for (int day = 0; day < 256; day++) {
        rotate(fish_per_timer.begin(), fish_per_timer.begin() + 1, fish_per_timer.end());
        fish_per_timer[6] += fish_per_timer[8];
        if (day == 79) part_1_res = accumulate(fish_per_timer.begin(), fish_per_timer.end(), 0LL);
    }
    part_2_res = accumulate(fish_per_timer.begin(), fish_per_timer.end(), 0LL);

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
