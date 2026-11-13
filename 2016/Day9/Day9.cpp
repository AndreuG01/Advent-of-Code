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

ll decompressed_length(const string& text, bool recursive) {
    // Only the length is needed: the decompressed text itself would be too big
    ll length = 0;
    size_t i = 0;
    while (i < text.size()) {
        if (text[i] == '(') {
            size_t end = text.find(')', i);
            vector<string> marker = split(text.substr(i + 1, end - i - 1), 'x');
            int count = stoi(marker[0]), times = stoi(marker[1]);
            string data = text.substr(end + 1, count);
            length += times * (recursive ? decompressed_length(data, true) : count);
            i = end + 1 + count;
        } else {
            length += 1;
            i += 1;
        }
    }
    return length;
}

int main(int argc, char** argv) {
    string file_content = read_text(argv[1]);

    // Whitespace is ignored
    string text;
    for (char c : file_content) {
        if (!isspace((unsigned char)c)) text += c;
    }

    cout << "Part 1 res: " << decompressed_length(text, false) << '\n';
    cout << "Part 2 res: " << decompressed_length(text, true) << '\n';
}
