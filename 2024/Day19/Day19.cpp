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

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    vector<string> patterns;
    stringstream patterns_section(file_content[0]);
    string pattern;
    while (patterns_section >> pattern) {
        if (pattern.back() == ',') pattern.pop_back();
        patterns.push_back(pattern);
    }

    ll part_1_res = 0;
    ll part_2_res = 0;
    for (size_t line = 2; line < file_content.size(); line++) {
        const string& design = file_content[line];
        // ways[i] counts the arrangements of the design from position i on. Every
        // arrangement starts with some towel that matches the beginning, followed
        // by any arrangement of what is left.
        vector<ll> ways(design.size() + 1, 0);
        ways[design.size()] = 1;
        for (int i = design.size() - 1; i >= 0; i--) {
            for (const string& towel : patterns) {
                if (design.compare(i, towel.size(), towel) == 0) ways[i] += ways[i + towel.size()];
            }
        }
        if (ways[0] > 0) part_1_res++;
        part_2_res += ways[0];
    }

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
