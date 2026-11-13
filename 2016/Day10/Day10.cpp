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

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    int part_1_res = 0;

    // The chips part 1 asks about: the example uses other values
    bool is_example = string(argv[1]).find("example") != string::npos;
    pair<int, int> wanted = is_example ? make_pair(2, 5) : make_pair(17, 61);

    map<string, map<int, vector<int>>> chips;
    map<int, array<pair<string, int>, 2>> rules;
    for (const string& line : file_content) {
        vector<string> words = split(line);
        if (words[0] == "value") {
            // e.g. "value 5 goes to bot 2"
            chips["bot"][stoi(words[5])].push_back(stoi(words[1]));
        } else {
            // e.g. "bot 2 gives low to bot 1 and high to output 0"
            rules[stoi(words[1])] = {make_pair(words[5], stoi(words[6])), make_pair(words[10], stoi(words[11]))};
        }
    }

    // Only a bot holding two chips can act, and each bot does so exactly once
    vector<int> ready;
    for (const auto& [bot, held] : chips["bot"]) {
        if (held.size() == 2) ready.push_back(bot);
    }
    while (!ready.empty()) {
        int bot = ready.back();
        ready.pop_back();
        int low = min(chips["bot"][bot][0], chips["bot"][bot][1]);
        int high = max(chips["bot"][bot][0], chips["bot"][bot][1]);
        chips["bot"][bot].clear();
        if (make_pair(low, high) == wanted) part_1_res = bot;

        int values[2] = {low, high};
        for (int i = 0; i < 2; i++) {
            auto [kind, target] = rules[bot][i];
            chips[kind][target].push_back(values[i]);
            if (kind == "bot" && chips["bot"][target].size() == 2) ready.push_back(target);
        }
    }

    int part_2_res = chips["output"][0][0] * chips["output"][1][0] * chips["output"][2][0];

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
