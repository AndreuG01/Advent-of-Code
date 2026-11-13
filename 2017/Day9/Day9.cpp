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

int main(int argc, char** argv) {
    string file_content = read_text(argv[1]);

    int part_1_res = 0;
    int part_2_res = 0;

    int depth = 0;
    bool in_garbage = false;
    for (size_t i = 0; i < file_content.size(); i++) {
        char c = file_content[i];
        if (in_garbage) {
            if (c == '!') {
                i++;  // skip the canceled character
            } else if (c == '>') {
                in_garbage = false;
            } else {
                part_2_res++;
            }
        } else if (c == '<') {
            in_garbage = true;
        } else if (c == '{') {
            depth++;
            part_1_res += depth;
        } else if (c == '}') {
            depth--;
        }
    }

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
