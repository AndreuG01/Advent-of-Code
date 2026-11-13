#include <algorithm>
#include <array>
#include <cctype>
#include <cstdint>
#include <deque>
#include <fstream>
#include <functional>
#include <iostream>
#include <map>
#include <numeric>
#include <queue>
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

// Every integer in a line, with its sign when it has one
vector<ll> numbers_in(const string& line) {
    vector<ll> numbers;
    size_t i = 0;
    while (i < line.size()) {
        bool negative = line[i] == '-' && i + 1 < line.size() && isdigit((unsigned char)line[i + 1]);
        if (isdigit((unsigned char)line[i]) || negative) {
            size_t end = i + (negative ? 1 : 0);
            ll value = 0;
            while (end < line.size() && isdigit((unsigned char)line[end])) value = value * 10 + (line[end++] - '0');
            numbers.push_back(negative ? -value : value);
            i = end;
        } else {
            i++;
        }
    }
    return numbers;
}

string common_letters(const string& a, const string& b) {
    string common;
    for (size_t i = 0; i < a.size(); i++) {
        if (a[i] == b[i]) common += a[i];
    }
    return common;
}

int main(int argc, char** argv) {
    vector<string> box_ids = read_lines(argv[1]);

    int twos = 0;
    int threes = 0;
    for (const string& box_id : box_ids) {
        map<char, int> counts;
        for (char c : box_id) counts[c]++;
        bool two = false, three = false;
        for (auto& [_, count] : counts) {
            two = two || count == 2;
            three = three || count == 3;
        }
        twos += two;
        threes += three;
    }
    int part_1_res = twos * threes;

    // Two ids that differ in exactly one position
    string part_2_res;
    for (size_t i = 0; i < box_ids.size(); i++) {
        for (size_t j = i + 1; j < box_ids.size(); j++) {
            string common = common_letters(box_ids[i], box_ids[j]);
            if (common.size() == box_ids[i].size() - 1 && part_2_res.empty()) part_2_res = common;
        }
    }

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
