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

const ll FACTOR_A = 16807;
const ll FACTOR_B = 48271;
const ll DIVISOR = 2147483647;
const ll LOW_BITS = 0xFFFF;

int main(int argc, char** argv) {
    vector<string> lines = read_lines(argv[1]);
    ll start_a = stoll(split(lines[0]).back());
    ll start_b = stoll(split(lines[1]).back());

    int part_1_res = 0;
    int part_2_res = 0;

    ll a = start_a, b = start_b;
    for (int i = 0; i < 40000000; i++) {
        a = a * FACTOR_A % DIVISOR;
        b = b * FACTOR_B % DIVISOR;
        if ((a & LOW_BITS) == (b & LOW_BITS)) part_1_res++;
    }

    // Part 2: each generator only hands over multiples of 4 and 8
    a = start_a, b = start_b;
    for (int i = 0; i < 5000000; i++) {
        do a = a * FACTOR_A % DIVISOR; while (a % 4 != 0);
        do b = b * FACTOR_B % DIVISOR; while (b % 8 != 0);
        if ((a & LOW_BITS) == (b & LOW_BITS)) part_2_res++;
    }

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
