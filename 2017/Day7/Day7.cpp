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

map<string, int> weights;
map<string, vector<string>> children;

int tower_weight(const string& name) {
    int total = weights[name];
    for (const string& child : children[name]) total += tower_weight(child);
    return total;
}

int fixed_weight(const string& name, int target) {
    vector<int> towers;
    for (const string& child : children[name]) towers.push_back(tower_weight(child));

    // The odd tower out is the only one with a weight nobody else has
    for (size_t i = 0; i < towers.size(); i++) {
        if (count(towers.begin(), towers.end(), towers[i]) == 1 && towers.size() > 2) {
            int other = towers[i] == towers[0] ? towers[1] : towers[0];
            return fixed_weight(children[name][i], other);
        }
    }
    // The disc above is balanced, so this program is the wrong one
    return weights[name] + target - tower_weight(name);
}

int main(int argc, char** argv) {
    set<string> held;
    for (string line : read_lines(argv[1])) {
        // e.g. "fwft (72) -> ktlj, cntj, xhth"
        line.erase(remove(line.begin(), line.end(), ','), line.end());
        vector<string> words = split(line);
        string name = words[0];
        weights[name] = stoi(words[1].substr(1, words[1].size() - 2));
        children[name] = {};
        for (size_t i = 3; i < words.size(); i++) {
            children[name].push_back(words[i]);
            held.insert(words[i]);
        }
    }

    // The bottom program is the only one nobody holds
    string part_1_res;
    for (const auto& [name, weight] : weights) {
        if (!held.count(name)) part_1_res = name;
    }
    int part_2_res = fixed_weight(part_1_res, tower_weight(part_1_res));

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
