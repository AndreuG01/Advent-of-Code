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
    int steps = stoi(read_text(argv[1]));

    vector<int> buffer = {0};
    int position = 0;
    for (int value = 1; value < 2018; value++) {
        position = (position + steps) % buffer.size() + 1;
        buffer.insert(buffer.begin() + position, value);
    }
    int part_1_res = buffer[(position + 1) % buffer.size()];
    int part_2_res = 0;

    // Part 2: 0 never moves from the front, so only inserts at position 1 matter
    // and the buffer itself is not needed
    position = 0;
    for (int value = 1; value <= 50000000; value++) {
        position = (position + steps) % value + 1;
        if (position == 1) part_2_res = value;
    }

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
