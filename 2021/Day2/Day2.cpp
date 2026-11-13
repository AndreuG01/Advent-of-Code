#include <algorithm>
#include <array>
#include <cctype>
#include <cstdlib>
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
#include <unordered_map>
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

vector<ll> find_numbers(const string& s) {
    // Every integer in the text, with its sign
    vector<ll> numbers;
    size_t i = 0;
    while (i < s.size()) {
        bool negative = s[i] == '-' && i + 1 < s.size() && isdigit((unsigned char)s[i + 1]);
        if (negative || isdigit((unsigned char)s[i])) {
            size_t used;
            numbers.push_back(stoll(s.substr(i), &used));
            i += used;
        } else {
            i += 1;
        }
    }
    return numbers;
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    ll horizontal_count = 0, vertical_count = 0;
    ll horizontal_count_2 = 0, vertical_count_2 = 0, aim = 0;

    for (const string& line : file_content) {
        vector<string> parts = split(line);
        string direction = parts[0];
        ll number = stoll(parts[1]);
        if (direction == "forward") {
            horizontal_count += number;
            horizontal_count_2 += number;
            vertical_count_2 += number * aim;
        } else if (direction == "down") {
            vertical_count += number;
            aim += number;
        } else if (direction == "up") {
            vertical_count -= number;
            aim -= number;
        }
    }

    ll part_1_res = horizontal_count * vertical_count;
    ll part_2_res = horizontal_count_2 * vertical_count_2;

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
