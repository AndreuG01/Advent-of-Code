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

int count_steps(vector<int> offsets, bool strange) {
    int position = 0;
    int steps = 0;
    while (position >= 0 && position < (int)offsets.size()) {
        int jump = offsets[position];
        offsets[position] += strange && jump >= 3 ? -1 : 1;
        position += jump;
        steps++;
    }
    return steps;
}

int main(int argc, char** argv) {
    vector<int> offsets;
    for (const string& line : read_lines(argv[1])) offsets.push_back(stoi(line));

    int part_1_res = count_steps(offsets, false);
    int part_2_res = count_steps(offsets, true);

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
