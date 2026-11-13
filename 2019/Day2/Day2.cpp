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

vector<ll> program;

ll run(vector<ll> memory) {
    size_t ip = 0;
    while (memory[ip] != 99) {
        ll a = memory[ip + 1], b = memory[ip + 2], target = memory[ip + 3];
        if (memory[ip] == 1) memory[target] = memory[a] + memory[b];
        else memory[target] = memory[a] * memory[b];
        ip += 4;
    }
    return memory[0];
}

ll run_with(ll noun, ll verb) {
    vector<ll> memory = program;
    memory[1] = noun;
    memory[2] = verb;
    return run(memory);
}

int main(int argc, char** argv) {
    for (const string& value : split(read_text(argv[1]), ',')) program.push_back(stoll(value));

    ll part_1_res = 0;
    ll part_2_res = 0;

    // The example is too short for the noun and verb of the puzzle: it runs as it is
    if (program.size() <= 12) {
        part_1_res = run(program);
    } else {
        part_1_res = run_with(12, 2);
        for (int noun = 0; noun < 100; noun++) {
            for (int verb = 0; verb < 100; verb++) {
                if (run_with(noun, verb) == 19690720) part_2_res = 100 * noun + verb;
            }
        }
    }

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
