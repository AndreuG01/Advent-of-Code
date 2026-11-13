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

string rotate_left(string chars, int steps) {
    int size = chars.size();
    steps = (steps % size + size) % size;
    return chars.substr(steps) + chars.substr(0, steps);
}

string rotate_on_letter(const string& chars, char letter) {
    int index = chars.find(letter);
    int steps = 1 + index + (index >= 4 ? 1 : 0);
    return rotate_left(chars, -steps);
}

string apply_operation(string chars, const vector<string>& words) {
    if (words[0] == "swap" && words[1] == "position") {
        swap(chars[stoi(words[2])], chars[stoi(words[5])]);
    } else if (words[0] == "swap") {
        swap(chars[chars.find(words[2][0])], chars[chars.find(words[5][0])]);
    } else if (words[0] == "rotate" && words[1] == "based") {
        chars = rotate_on_letter(chars, words[6][0]);
    } else if (words[0] == "rotate") {
        int steps = stoi(words[2]);
        chars = rotate_left(chars, words[1] == "left" ? steps : -steps);
    } else if (words[0] == "reverse") {
        reverse(chars.begin() + stoi(words[2]), chars.begin() + stoi(words[4]) + 1);
    } else {  // move
        int x = stoi(words[2]), y = stoi(words[5]);
        char letter = chars[x];
        chars.erase(x, 1);
        chars.insert(chars.begin() + y, letter);
    }
    return chars;
}

string undo(string chars, const vector<string>& words) {
    if (words[0] == "rotate" && words[1] == "based") {
        // No direct inverse: look for the rotation that would have given this
        for (size_t steps = 0; steps < chars.size(); steps++) {
            string candidate = rotate_left(chars, steps);
            if (rotate_on_letter(candidate, words[6][0]) == chars) return candidate;
        }
    } else if (words[0] == "rotate") {
        int steps = stoi(words[2]);
        return rotate_left(chars, words[1] == "left" ? -steps : steps);
    } else if (words[0] == "move") {
        int x = stoi(words[2]), y = stoi(words[5]);
        char letter = chars[y];
        chars.erase(y, 1);
        chars.insert(chars.begin() + x, letter);
        return chars;
    }
    return apply_operation(chars, words);  // swaps and reversals undo themselves
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    // The example scrambles a shorter password
    bool is_example = string(argv[1]).find("example") != string::npos;
    string password = is_example ? "abcde" : "abcdefgh";
    string scrambled = is_example ? "decab" : "fbgdceah";

    vector<vector<string>> operations;
    for (const string& line : file_content) operations.push_back(split(line));

    string part_1_res = password;
    for (const auto& words : operations) part_1_res = apply_operation(part_1_res, words);

    string part_2_res = scrambled;
    for (int i = (int)operations.size() - 1; i >= 0; i--) part_2_res = undo(part_2_res, operations[i]);

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
