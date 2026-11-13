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

vector<string> file_content;

bool is_key(const vector<string>& keypad, int row, int col) {
    return row >= 0 && row < (int)keypad.size() && col >= 0 && col < (int)keypad[row].size() && keypad[row][col] != ' ';
}

string bathroom_code(const vector<string>& keypad) {
    // Both keypads start on the 5
    int row = 0, col = 0;
    for (size_t i = 0; i < keypad.size(); i++) {
        if (keypad[i].find('5') != string::npos) {
            row = i;
            col = keypad[i].find('5');
        }
    }

    string code;
    for (const string& line : file_content) {
        for (char move : line) {
            int new_row = row + (move == 'D') - (move == 'U');
            int new_col = col + (move == 'R') - (move == 'L');
            if (is_key(keypad, new_row, new_col)) {  // moves off the keypad are ignored
                row = new_row;
                col = new_col;
            }
        }
        code += keypad[row][col];
    }
    return code;
}

int main(int argc, char** argv) {
    file_content = read_lines(argv[1]);

    vector<string> square_keypad = {"123", "456", "789"};
    vector<string> diamond_keypad = {"  1  ", " 234 ", "56789", " ABC ", "  D  "};

    cout << "Part 1 res: " << bathroom_code(square_keypad) << '\n';
    cout << "Part 2 res: " << bathroom_code(diamond_keypad) << '\n';
}
