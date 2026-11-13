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

map<int, set<int>> rules_after, rules_before;

int part_2(const vector<int>& line) {
    vector<int> good_sorting;  // Reversed
    deque<int> queue;
    map<int, int> mapping;
    for (int v : line) {
        int count = 0;
        for (int other : line) count += rules_before[v].count(other);
        mapping[v] = count;
    }
    for (int elem : line) {
        if (mapping[elem] == 0) queue.push_back(elem);
    }
    while (!queue.empty()) {
        int curr = queue.front();
        queue.pop_front();
        good_sorting.push_back(curr);
        for (int val : rules_after[curr]) {
            if (mapping.count(val)) {
                mapping[val]--;
                if (mapping[val] == 0) queue.push_back(val);
            }
        }
    }
    return good_sorting[good_sorting.size() / 2];
}

int part_1(const vector<int>& line) {
    for (size_t i = 0; i < line.size(); i++) {
        for (size_t j = 0; j < i; j++) {
            if (rules_before[line[i]].count(line[j])) return 0;
        }
    }
    return line[line.size() / 2];
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    int part_1_res = 0;
    int part_2_res = 0;
    bool adding_rules = true;
    for (const string& line : file_content) {
        if (line.empty()) {
            adding_rules = false;
            continue;
        }
        if (adding_rules) {
            vector<string> parts = split(line, '|');
            int x = stoi(parts[0]), y = stoi(parts[1]);
            rules_before[x].insert(y);
            rules_after[y].insert(x);
        } else {
            vector<int> pages;
            for (const string& page : split(line, ',')) pages.push_back(stoi(page));
            int res = part_1(pages);
            part_1_res += res;
            if (res == 0) part_2_res += part_2(pages);
        }
    }

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
