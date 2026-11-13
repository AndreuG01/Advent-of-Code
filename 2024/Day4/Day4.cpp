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

// The letters found walking from (i, j) in the direction (di, dj), or "" if it leaves the grid
string word_at(const vector<string>& content, int i, int j, int di, int dj, int length) {
    string word;
    for (int tmp = 0; tmp < length; tmp++) {
        int x = i + di * tmp, y = j + dj * tmp;
        if (x < 0 || y < 0 || x >= (int)content.size() || y >= (int)content[0].size()) return "";
        word += content[x][y];
    }
    return word;
}

int part_1(const vector<string>& content) {
    int directions[8][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}, {1, 1}, {1, -1}, {-1, 1}, {-1, -1}};
    int res = 0;
    for (int i = 0; i < (int)content.size(); i++) {
        for (int j = 0; j < (int)content[0].size(); j++) {
            for (auto& d : directions) {
                if (word_at(content, i, j, d[0], d[1], 4) == "XMAS") res++;
            }
        }
    }
    return res;
}

int part_2(const vector<string>& content) {
    int res = 0;
    for (int i = 1; i + 1 < (int)content.size(); i++) {
        for (int j = 1; j + 1 < (int)content[0].size(); j++) {
            // Both diagonals through the middle A have to read MAS or SAM
            string first = word_at(content, i - 1, j - 1, 1, 1, 3);
            string second = word_at(content, i - 1, j + 1, 1, -1, 3);
            if ((first == "MAS" || first == "SAM") && (second == "MAS" || second == "SAM")) res++;
        }
    }
    return res;
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    cout << "Part 1 res: " << part_1(file_content) << '\n';
    cout << "Part 2 res: " << part_2(file_content) << '\n';
}
