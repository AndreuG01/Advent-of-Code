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

ll seed, multiplier;

ll next_value(ll value) {
    ll bits = value | 65536;
    value = seed;
    while (true) {
        value = (((value + (bits & 255)) & 16777215) * multiplier) & 16777215;
        if (bits < 256) return value;
        bits /= 256;
    }
}

int main(int argc, char** argv) {
    vector<string> lines = read_lines(argv[1]);

    // The program only stops when a generated number equals register 0, so the
    // program is this same loop written directly, reading its two constants from
    // the input (the first line is the #ip one)
    seed = numbers_in(lines[8])[0];
    multiplier = numbers_in(lines[12])[1];

    // Part 1: the first number generated stops the program soonest.
    // Part 2: the numbers end up repeating, so the last new one takes the longest
    set<ll> seen;
    ll value = next_value(0);
    ll part_1_res = value;
    ll part_2_res = 0;
    while (!seen.count(value)) {
        seen.insert(value);
        part_2_res = value;
        value = next_value(value);
    }

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
