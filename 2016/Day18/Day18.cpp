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

string file_content;

int safe_tiles(int num_rows) {
    int width = file_content.size();
    // One extra safe tile on each side, so the walls need no special case
    vector<char> row(width + 2, 0), next_row(width + 2, 0);
    for (int i = 0; i < width; i++) row[i + 1] = file_content[i] == '^';

    int safe = 0;
    for (int r = 0; r < num_rows; r++) {
        for (int i = 1; i <= width; i++) {
            safe += !row[i];
            // All four rules of the puzzle say the same: a tile is a trap when its
            // left and right tiles differ
            next_row[i] = row[i - 1] != row[i + 1];
        }
        swap(row, next_row);
    }
    return safe;
}

int main(int argc, char** argv) {
    file_content = read_text(argv[1]);

    // The example has fewer rows
    bool is_example = string(argv[1]).find("example") != string::npos;

    cout << "Part 1 res: " << safe_tiles(is_example ? 10 : 40) << '\n';
    cout << "Part 2 res: " << safe_tiles(400000) << '\n';
}
