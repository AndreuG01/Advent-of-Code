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

const int BLOCK_LENGTH = 18;
const int NUM_DIGITS = 14;

// The program is 14 almost equal blocks, one per digit, that use z as a stack of base 26 numbers.
// Blocks with "div z 1" push digit + C. Blocks with "div z 26" pop it, and z only ends at 0 if
// every one of them finds digit = previous digit + C + B, with B from "add x B" and C from "add y C".
string find_model_number(const vector<string>& lines, bool largest) {
    int digits[NUM_DIGITS];
    vector<pair<int, int>> stack;
    for (int i = 0; i < NUM_DIGITS; i++) {
        int divide = stoi(split(lines[i * BLOCK_LENGTH + 4])[2]);
        int b = stoi(split(lines[i * BLOCK_LENGTH + 5])[2]);
        int c = stoi(split(lines[i * BLOCK_LENGTH + 15])[2]);
        if (divide == 1) {
            stack.push_back({i, c});
        } else {
            auto [previous, previous_c] = stack.back();
            stack.pop_back();
            int difference = previous_c + b;  // digits[i] = digits[previous] + difference
            digits[previous] = largest ? min(9, 9 - difference) : max(1, 1 - difference);
            digits[i] = digits[previous] + difference;
        }
    }

    string model_number;
    for (int digit : digits) model_number += to_string(digit);
    return model_number;
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    string part_1_res = find_model_number(file_content, true);
    string part_2_res = find_model_number(file_content, false);

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
