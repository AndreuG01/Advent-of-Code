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

int width, height;
vector<vector<bool>> screen;

void rect(int wide, int tall) {
    for (int row = 0; row < tall; row++) {
        for (int col = 0; col < wide; col++) screen[row][col] = true;
    }
}

void rotate_row(int row, int by) {
    vector<bool> old = screen[row];
    for (int col = 0; col < width; col++) screen[row][col] = old[((col - by) % width + width) % width];
}

void rotate_column(int col, int by) {
    vector<bool> column;
    for (int row = 0; row < height; row++) column.push_back(screen[row][col]);
    for (int row = 0; row < height; row++) screen[row][col] = column[((row - by) % height + height) % height];
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    int part_1_res = 0;
    string part_2_res;

    // The example uses a smaller screen
    bool is_example = string(argv[1]).find("example") != string::npos;
    width = is_example ? 7 : 50;
    height = is_example ? 3 : 6;
    screen.assign(height, vector<bool>(width, false));

    for (const string& line : file_content) {
        vector<string> words = split(line);
        if (words[0] == "rect") {
            // e.g. "rect 3x2"
            vector<string> size = split(words[1], 'x');
            rect(stoi(size[0]), stoi(size[1]));
        } else if (words[1] == "row") {
            // e.g. "rotate row y=0 by 4"
            rotate_row(stoi(words[2].substr(2)), stoi(words[4]));
        } else {
            // e.g. "rotate column x=1 by 1"
            rotate_column(stoi(words[2].substr(2)), stoi(words[4]));
        }
    }

    for (const auto& row : screen) part_1_res += count(row.begin(), row.end(), true);

    // Part 2: the screen shows letters 5 columns wide, the last one usually empty
    map<string, char> font = {
        {".##..#..#.#..#.####.#..#.#..#.", 'A'},
        {"###..#..#.###..#..#.#..#.###..", 'B'},
        {".##..#..#.#....#....#..#..##..", 'C'},
        {"####.#....###..#....#....####.", 'E'},
        {"####.#....###..#....#....#....", 'F'},
        {".##..#..#.#....#.##.#..#..###.", 'G'},
        {"#..#.#..#.####.#..#.#..#.#..#.", 'H'},
        {".###...#....#....#....#...###.", 'I'},
        {"..##....#....#....#.#..#..##..", 'J'},
        {"#..#.#.#..##...#.#..#.#..#..#.", 'K'},
        {"#....#....#....#....#....####.", 'L'},
        {".##..#..#.#..#.#..#.#..#..##..", 'O'},
        {"###..#..#.#..#.###..#....#....", 'P'},
        {"###..#..#.#..#.###..#.#..#..#.", 'R'},
        {".###.#....#.....##.....#.###..", 'S'},
        {"#..#.#..#.#..#.#..#.#..#..##..", 'U'},
        {"#...##...#.#.#...#....#....#..", 'Y'},
        {"####....#...#...#...#....####.", 'Z'},
    };

    for (int start = 0; start < width - 4; start += 5) {
        string shape;
        for (int row = 0; row < height; row++) {
            for (int col = start; col < start + 5; col++) shape += screen[row][col] ? '#' : '.';
        }
        part_2_res += font.count(shape) ? font[shape] : '?';
    }

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
