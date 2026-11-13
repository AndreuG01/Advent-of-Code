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

vector<string> rotate(const vector<string>& pattern) {
    int size = pattern.size();
    vector<string> rotated(size, string(size, ' '));
    for (int row = 0; row < size; row++) {
        for (int col = 0; col < size; col++) rotated[row][col] = pattern[size - 1 - col][row];
    }
    return rotated;
}

string join(const vector<string>& pattern) {
    string joined;
    for (const string& row : pattern) joined += row + "/";
    joined.pop_back();
    return joined;
}

map<string, vector<string>> rules;

vector<string> enhance(const vector<string>& grid) {
    int block = grid.size() % 2 == 0 ? 2 : 3;
    vector<string> new_grid;
    for (size_t top = 0; top < grid.size(); top += block) {
        vector<string> new_rows(block + 1);
        for (size_t left = 0; left < grid.size(); left += block) {
            vector<string> square;
            for (int i = 0; i < block; i++) square.push_back(grid[top + i].substr(left, block));
            const vector<string>& result = rules[join(square)];
            for (int i = 0; i <= block; i++) new_rows[i] += result[i];
        }
        new_grid.insert(new_grid.end(), new_rows.begin(), new_rows.end());
    }
    return new_grid;
}

int pixels_on(const vector<string>& grid) {
    int total = 0;
    for (const string& row : grid) total += count(row.begin(), row.end(), '#');
    return total;
}

int main(int argc, char** argv) {
    // Store every rotation and flip of each rule, so a lookup is enough
    for (const string& line : read_lines(argv[1])) {
        size_t arrow = line.find(" => ");
        vector<string> pattern = split(line.substr(0, arrow), '/');
        vector<string> result = split(line.substr(arrow + 4), '/');
        for (int i = 0; i < 4; i++) {
            pattern = rotate(pattern);
            rules[join(pattern)] = result;
            vector<string> flipped(pattern.rbegin(), pattern.rend());
            rules[join(flipped)] = result;
        }
    }

    // The example only has rules for two enhancements
    bool example = strstr(argv[1], "example");
    int part_1_iterations = example ? 2 : 5;
    int part_2_iterations = example ? 2 : 18;

    int part_1_res = 0;
    vector<string> grid = {".#.", "..#", "###"};
    for (int iteration = 1; iteration <= part_2_iterations; iteration++) {
        grid = enhance(grid);
        if (iteration == part_1_iterations) part_1_res = pixels_on(grid);
    }
    int part_2_res = pixels_on(grid);

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
