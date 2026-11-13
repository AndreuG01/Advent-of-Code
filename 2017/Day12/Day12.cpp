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

map<int, vector<int>> pipes;

set<int> find_group(int start) {
    set<int> group = {start};
    vector<int> pending = {start};
    while (!pending.empty()) {
        int program = pending.back();
        pending.pop_back();
        for (int other : pipes[program]) {
            if (group.insert(other).second) pending.push_back(other);
        }
    }
    return group;
}

int main(int argc, char** argv) {
    for (string line : read_lines(argv[1])) {
        // e.g. "2 <-> 0, 3, 4"
        line.erase(remove(line.begin(), line.end(), ','), line.end());
        vector<string> words = split(line);
        for (size_t i = 2; i < words.size(); i++) pipes[stoi(words[0])].push_back(stoi(words[i]));
    }

    int part_1_res = find_group(0).size();
    int part_2_res = 0;

    set<int> pending_programs;
    for (const auto& [program, others] : pipes) pending_programs.insert(program);
    while (!pending_programs.empty()) {
        for (int program : find_group(*pending_programs.begin())) pending_programs.erase(program);
        part_2_res++;
    }

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
