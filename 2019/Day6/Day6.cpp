#include <algorithm>
#include <array>
#include <cstdint>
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

// parents[x] = the object that x orbits
map<string, string> parents;

vector<string> path_to_com(string name) {
    vector<string> path;
    while (parents.count(name)) {
        name = parents[name];
        path.push_back(name);
    }
    return path;
}

int main(int argc, char** argv) {
    for (const string& line : read_lines(argv[1])) {
        vector<string> parts = split(line, ')');
        parents[parts[1]] = parts[0];
    }

    int part_1_res = 0;
    int part_2_res = 0;
    for (const auto& [name, center] : parents) part_1_res += path_to_com(name).size();

    // The transfers go up to the first common object and back down
    if (parents.count("YOU") && parents.count("SAN")) {
        vector<string> you = path_to_com("YOU");
        vector<string> santa = path_to_com("SAN");
        set<string> you_set(you.begin(), you.end());
        set<string> santa_set(santa.begin(), santa.end());
        for (const string& name : you_set) part_2_res += !santa_set.count(name);
        for (const string& name : santa_set) part_2_res += !you_set.count(name);
    }

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
