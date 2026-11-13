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

struct Rule {
    int write, move;
    string next_state;
};

string last_word(string line) {
    while (line.back() == '.' || line.back() == ':') line.pop_back();
    return split(line).back();
}

int main(int argc, char** argv) {
    vector<string> lines = read_lines(argv[1]);
    string state = last_word(lines[0]);
    int steps = stoi(split(lines[1])[5]);

    // rules[state][value] = what to do
    map<string, array<Rule, 2>> rules;
    for (size_t i = 3; i + 8 < lines.size() + 1; i += 10) {
        array<Rule, 2>& rule = rules[last_word(lines[i])];
        for (int value = 0; value < 2; value++) {
            size_t first = i + 2 + value * 4;
            rule[value] = {stoi(last_word(lines[first])), last_word(lines[first + 1]) == "right" ? 1 : -1,
                           last_word(lines[first + 2])};
        }
    }

    map<int, int> tape;
    int cursor = 0;
    for (int step = 0; step < steps; step++) {
        int& slot = tape[cursor];
        const Rule& rule = rules[state][slot];
        slot = rule.write;
        cursor += rule.move;
        state = rule.next_state;
    }

    int part_1_res = 0;
    for (const auto& [position, value] : tape) part_1_res += value;
    int part_2_res = 0;

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
