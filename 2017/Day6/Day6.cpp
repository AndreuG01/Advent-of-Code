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
    stringstream stream(read_text(argv[1]));
    vector<int> banks;
    int value;
    while (stream >> value) banks.push_back(value);

    int part_1_res = 0;

    // seen[configuration] = cycle in which it first appeared
    map<vector<int>, int> seen;
    while (!seen.count(banks)) {
        seen[banks] = part_1_res;
        // max_element returns the lowest bank on ties
        int position = max_element(banks.begin(), banks.end()) - banks.begin();
        int blocks = banks[position];
        banks[position] = 0;
        for (int i = 0; i < blocks; i++) {
            position = (position + 1) % banks.size();
            banks[position]++;
        }
        part_1_res++;
    }
    int part_2_res = part_1_res - seen[banks];

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
