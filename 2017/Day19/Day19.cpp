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

vector<string> diagram;

char tile(int row, int col) {
    if (row >= 0 && row < (int)diagram.size() && col >= 0 && col < (int)diagram[row].size()) {
        return diagram[row][col];
    }
    return ' ';
}

int main(int argc, char** argv) {
    diagram = read_lines(argv[1]);

    string part_1_res;
    int part_2_res = 0;

    int row = 0;
    int col = diagram[0].find('|');
    int d_row = 1, d_col = 0;
    while (tile(row, col) != ' ') {
        char current = tile(row, col);
        if (isalpha((unsigned char)current)) {
            part_1_res += current;
        } else if (current == '+') {
            // Turn left or right, whichever side has a line
            if (tile(row + d_col, col + d_row) != ' ') {
                swap(d_row, d_col);
            } else {
                int old_row = d_row;
                d_row = -d_col;
                d_col = -old_row;
            }
        }
        row += d_row;
        col += d_col;
        part_2_res++;
    }

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
