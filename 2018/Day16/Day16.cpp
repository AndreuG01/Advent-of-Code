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

typedef array<ll, 6> Registers;

ll operate(const string& name, const Registers& r, ll a, ll b) {
    if (name == "addr") return r[a] + r[b];
    if (name == "addi") return r[a] + b;
    if (name == "mulr") return r[a] * r[b];
    if (name == "muli") return r[a] * b;
    if (name == "banr") return r[a] & r[b];
    if (name == "bani") return r[a] & b;
    if (name == "borr") return r[a] | r[b];
    if (name == "bori") return r[a] | b;
    if (name == "setr") return r[a];
    if (name == "seti") return a;
    if (name == "gtir") return a > r[b];
    if (name == "gtri") return r[a] > b;
    if (name == "gtrr") return r[a] > r[b];
    if (name == "eqir") return a == r[b];
    if (name == "eqri") return r[a] == b;
    return r[a] == r[b];  // eqrr
}

const vector<string> NAMES = {"addr", "addi", "mulr", "muli", "banr", "bani", "borr", "bori",
                              "setr", "seti", "gtir", "gtri", "gtrr", "eqir", "eqri", "eqrr"};

Registers run(const string& name, const Registers& registers, ll a, ll b, ll c) {
    Registers result = registers;
    result[c] = operate(name, registers, a, b);
    return result;
}

vector<string> split_blocks(const string& text, const string& separator) {
    vector<string> blocks;
    size_t start = 0, end;
    while ((end = text.find(separator, start)) != string::npos) {
        blocks.push_back(text.substr(start, end - start));
        start = end + separator.size();
    }
    blocks.push_back(text.substr(start));
    return blocks;
}

int main(int argc, char** argv) {
    string file_content = read_text(argv[1]);

    // The samples and the test program are separated by a few empty lines
    vector<string> parts = split_blocks(file_content, "\n\n\n\n");
    vector<string> samples = split_blocks(parts[0], "\n\n");

    // possible[opcode] = the operations that fit every sample seen with that opcode
    int part_1_res = 0;
    map<int, set<string>> possible;
    for (const string& sample : samples) {
        vector<ll> numbers = numbers_in(sample);
        Registers before = {numbers[0], numbers[1], numbers[2], numbers[3], 0, 0};
        Registers after = {numbers[8], numbers[9], numbers[10], numbers[11], 0, 0};
        int opcode = numbers[4];
        ll a = numbers[5], b = numbers[6], c = numbers[7];

        set<string> matching;
        for (const string& name : NAMES) {
            if (run(name, before, a, b, c) == after) matching.insert(name);
        }
        if (matching.size() >= 3) part_1_res++;

        if (!possible.count(opcode)) {
            possible[opcode] = matching;
        } else {
            set<string> common;
            for (const string& name : possible[opcode]) {
                if (matching.count(name)) common.insert(name);
            }
            possible[opcode] = common;
        }
    }

    // An opcode with a single option takes that option away from the others
    map<int, string> opcodes;
    while (true) {
        auto single = find_if(possible.begin(), possible.end(), [](const auto& entry) { return entry.second.size() == 1; });
        if (single == possible.end()) break;
        int opcode = single->first;
        string name = *single->second.begin();
        possible.erase(single);
        opcodes[opcode] = name;
        for (auto& [_, names] : possible) names.erase(name);
    }

    Registers registers = {0, 0, 0, 0, 0, 0};
    if (parts.size() > 1) {
        stringstream program(parts[1]);
        string line;
        while (getline(program, line)) {
            vector<ll> numbers = numbers_in(line);
            registers = run(opcodes[numbers[0]], registers, numbers[1], numbers[2], numbers[3]);
        }
    }

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << registers[0] << endl;
}
