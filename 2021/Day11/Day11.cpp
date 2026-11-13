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

const int SIZE_MATRIX = 10;

int values[SIZE_MATRIX][SIZE_MATRIX];
bool flashed[SIZE_MATRIX][SIZE_MATRIX];

int flash(int row, int column, int flashes) {
    if (row >= 0 && row < SIZE_MATRIX && column >= 0 && column < SIZE_MATRIX) {
        values[row][column] += 1;
        if (flashed[row][column]) {
            values[row][column] = 0;
            return flashes;
        }
        if (values[row][column] > 9) {
            flashed[row][column] = true;
            flashes += 1;
            for (int i : {row + 1, row - 1, row}) {
                for (int j : {column, column + 1, column - 1}) {
                    if (i != row || j != column) flashes = flash(i, j, flashes);
                }
            }
            values[row][column] = 0;
        }
    }
    return flashes;
}

int step() {
    memset(flashed, 0, sizeof(flashed));
    int flashes = 0;
    // First, we increase the energy value by 1
    for (int row = 0; row < SIZE_MATRIX; row++) {
        for (int column = 0; column < SIZE_MATRIX; column++) values[row][column] += 1;
    }
    // We look for flashed octopus
    for (int row = 0; row < SIZE_MATRIX; row++) {
        for (int column = 0; column < SIZE_MATRIX; column++) {
            if (values[row][column] > 9) flashes += flash(row, column, 0);
        }
    }
    return flashes;
}

bool flashed_simultaneously() {
    for (int row = 0; row < SIZE_MATRIX; row++) {
        for (int column = 0; column < SIZE_MATRIX; column++) {
            if (values[row][column] != 0) return false;
        }
    }
    return true;
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    for (int row = 0; row < SIZE_MATRIX; row++) {
        for (int column = 0; column < SIZE_MATRIX; column++) values[row][column] = file_content[row][column] - '0';
    }

    int part_1_res = 0;
    int part_2_res = 0;

    while (!flashed_simultaneously()) {
        int flashes = step();
        part_2_res += 1;
        if (part_2_res <= 100) part_1_res += flashes;
    }

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
