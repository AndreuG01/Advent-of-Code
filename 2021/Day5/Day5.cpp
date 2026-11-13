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

int count_overlaps(const vector<string>& file_content, bool diagonals) {
    map<pair<int, int>, int> all_points_counter;
    for (const string& line : file_content) {
        vector<ll> numbers = find_numbers(line);
        int x1 = numbers[0], y1 = numbers[1], x2 = numbers[2], y2 = numbers[3];

        if (x1 != x2 && y1 != y2 && !diagonals) continue;

        // Each step moves x and y by -1, 0 or 1
        int step_x = (x2 > x1) - (x2 < x1);
        int step_y = (y2 > y1) - (y2 < y1);
        int steps = max(abs(x2 - x1), abs(y2 - y1));
        for (int i = 0; i <= steps; i++) all_points_counter[{x1 + i * step_x, y1 + i * step_y}] += 1;
    }

    int total_duplicates = 0;
    for (const auto& [point, count] : all_points_counter) {
        if (count > 1) total_duplicates += 1;
    }
    return total_duplicates;
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    int part_1_res = count_overlaps(file_content, false);
    int part_2_res = count_overlaps(file_content, true);

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
