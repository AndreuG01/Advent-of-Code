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

// requirements[step] = the steps that must finish before it
map<char, set<char>> requirements;
set<char> steps;

vector<char> available(const set<char>& done, const set<char>& started) {
    vector<char> result;
    for (char step : steps) {
        if (started.count(step)) continue;
        if (includes(done.begin(), done.end(), requirements[step].begin(), requirements[step].end())) result.push_back(step);
    }
    return result;
}

int main(int argc, char** argv) {
    for (const string& line : read_lines(argv[1])) {
        // "Step C must be finished before step A can begin."
        char before = line[5], after = line[36];
        requirements[after].insert(before);
        steps.insert(before);
        steps.insert(after);
    }

    string part_1_res;
    set<char> placed;
    while (part_1_res.size() < steps.size()) {
        char next = available(placed, placed)[0];
        part_1_res += next;
        placed.insert(next);
    }

    // The example has fewer workers and shorter steps than the real input
    bool example = string(argv[1]).find("example") != string::npos;
    size_t workers = example ? 2 : 5;
    int base_time = example ? 0 : 60;

    set<char> done, started;
    map<char, int> running;  // step -> second it ends
    int second = 0;
    while (done.size() < steps.size()) {
        for (char step : available(done, started)) {
            if (running.size() < workers) {
                running[step] = second + base_time + step - 'A' + 1;
                started.insert(step);
            }
        }

        // Jump to the moment the next step ends
        second = INT32_MAX;
        for (auto& [_, end] : running) second = min(second, end);
        for (auto it = running.begin(); it != running.end();) {
            if (it->second == second) {
                done.insert(it->first);
                it = running.erase(it);
            } else {
                it++;
            }
        }
    }

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << second << endl;
}
