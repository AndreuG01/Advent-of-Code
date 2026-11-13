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

map<string, vector<string>> graph_map;

bool is_big(const string& cave) {
    return isupper((unsigned char)cave[0]);
}

// Depth first search. visited_small has the small caves of the current path.
int count_paths(const string& node, set<string>& visited_small, bool can_repeat) {
    if (node == "end") return 1;

    int paths = 0;
    for (const string& child : graph_map[node]) {
        if (child == "start") continue;
        if (is_big(child)) {
            paths += count_paths(child, visited_small, can_repeat);
        } else if (!visited_small.count(child)) {
            visited_small.insert(child);
            paths += count_paths(child, visited_small, can_repeat);
            visited_small.erase(child);
        } else if (can_repeat) {
            // Second visit to this small cave: it stays in visited_small and no more repeats are allowed
            paths += count_paths(child, visited_small, false);
        }
    }
    return paths;
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    for (const string& line : file_content) {
        vector<string> content = split(line, '-');
        graph_map[content[0]].push_back(content[1]);
        graph_map[content[1]].push_back(content[0]);
    }

    set<string> visited_small;
    int part_1_res = count_paths("start", visited_small, false);
    int part_2_res = count_paths("start", visited_small, true);

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
