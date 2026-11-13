#include <algorithm>
#include <array>
#include <cstdint>
#include <cmath>
#include <cstring>
#include <deque>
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

bool is_triangle(array<int, 3> sides) {
    sort(sides.begin(), sides.end());
    return sides[0] + sides[1] > sides[2];
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    int part_1_res = 0;
    int part_2_res = 0;

    vector<array<int, 3>> rows;
    for (const string& line : file_content) {
        stringstream stream(line);
        array<int, 3> row;
        stream >> row[0] >> row[1] >> row[2];
        rows.push_back(row);
    }

    for (const auto& row : rows) part_1_res += is_triangle(row);

    // Part 2: every three rows hold three triangles, one per column
    for (size_t i = 0; i + 2 < rows.size(); i += 3) {
        for (int col = 0; col < 3; col++) {
            part_2_res += is_triangle({rows[i][col], rows[i + 1][col], rows[i + 2][col]});
        }
    }

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
