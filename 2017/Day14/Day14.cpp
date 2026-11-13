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

// The 16 dense numbers of a knot hash
vector<int> knot_hash(const string& text) {
    vector<int> lengths;
    for (unsigned char c : text) lengths.push_back(c);
    for (int length : {17, 31, 73, 47, 23}) lengths.push_back(length);

    vector<int> marks(256);
    iota(marks.begin(), marks.end(), 0);
    int position = 0, skip = 0;
    for (int round = 0; round < 64; round++) {
        for (int length : lengths) {
            for (int i = 0; i < length / 2; i++) {
                swap(marks[(position + i) % 256], marks[(position + length - 1 - i) % 256]);
            }
            position = (position + length + skip) % 256;
            skip++;
        }
    }

    vector<int> dense_hash;
    for (int block = 0; block < 256; block += 16) {
        int dense = 0;
        for (int i = 0; i < 16; i++) dense ^= marks[block + i];
        dense_hash.push_back(dense);
    }
    return dense_hash;
}

int main(int argc, char** argv) {
    string file_content = read_text(argv[1]);

    vector<string> rows;
    for (int row = 0; row < 128; row++) {
        string bits;
        for (int dense : knot_hash(file_content + "-" + to_string(row))) {
            for (int bit = 7; bit >= 0; bit--) bits += dense >> bit & 1 ? '1' : '0';
        }
        rows.push_back(bits);
    }

    int part_1_res = 0;
    int part_2_res = 0;
    for (const string& row : rows) part_1_res += count(row.begin(), row.end(), '1');

    // Every used square that is still unseen starts a new region
    set<pair<int, int>> seen;
    for (int row = 0; row < 128; row++) {
        for (int col = 0; col < 128; col++) {
            if (rows[row][col] == '0' || seen.count({row, col})) continue;
            part_2_res++;
            seen.insert({row, col});
            vector<pair<int, int>> pending = {{row, col}};
            while (!pending.empty()) {
                auto [r, c] = pending.back();
                pending.pop_back();
                int next[4][2] = {{r + 1, c}, {r - 1, c}, {r, c + 1}, {r, c - 1}};
                for (auto& [next_r, next_c] : next) {
                    if (next_r < 0 || next_r >= 128 || next_c < 0 || next_c >= 128) continue;
                    if (rows[next_r][next_c] == '1' && seen.insert({next_r, next_c}).second) {
                        pending.push_back({next_r, next_c});
                    }
                }
            }
        }
    }

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
