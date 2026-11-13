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

bool holds(int a, const string& comparison, int b) {
    if (comparison == ">") return a > b;
    if (comparison == "<") return a < b;
    if (comparison == ">=") return a >= b;
    if (comparison == "<=") return a <= b;
    if (comparison == "==") return a == b;
    return a != b;
}

int main(int argc, char** argv) {
    int part_2_res = 0;

    map<string, int> registers;
    for (const string& line : read_lines(argv[1])) {
        // e.g. "c inc -20 if c == 10"
        vector<string> words = split(line);
        registers[words[0]] += 0;
        if (holds(registers[words[4]], words[5], stoi(words[6]))) {
            registers[words[0]] += words[1] == "inc" ? stoi(words[2]) : -stoi(words[2]);
            part_2_res = max(part_2_res, registers[words[0]]);
        }
    }

    int part_1_res = INT32_MIN;
    for (const auto& [name, value] : registers) part_1_res = max(part_1_res, value);

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
