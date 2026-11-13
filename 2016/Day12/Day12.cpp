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

vector<vector<string>> program;

bool is_register(const string& operand) {
    return operand[0] >= 'a' && operand[0] <= 'd';
}

ll value(const array<ll, 4>& registers, const string& operand) {
    return is_register(operand) ? registers[operand[0] - 'a'] : stoll(operand);
}

bool is_add_loop(size_t i) {
    // "inc x, dec y, jnz y -2" adds y to x one by one
    if (i + 2 >= program.size()) return false;
    const auto& first = program[i];
    const auto& second = program[i + 1];
    const auto& third = program[i + 2];
    return first[0] == "inc" && second[0] == "dec" && third[0] == "jnz" && third[1] == second[1] && third[2] == "-2";
}

ll run(ll c) {
    array<ll, 4> registers = {0, 0, c, 0};
    ll i = 0;
    while (i < (ll)program.size()) {
        if (is_add_loop(i)) {
            ll& target = registers[program[i][1][0] - 'a'];
            ll& counter = registers[program[i + 1][1][0] - 'a'];
            target += counter;
            counter = 0;
            i += 3;
            continue;
        }

        const auto& instruction = program[i];
        if (instruction[0] == "cpy") {
            registers[instruction[2][0] - 'a'] = value(registers, instruction[1]);
        } else if (instruction[0] == "inc") {
            registers[instruction[1][0] - 'a'] += 1;
        } else if (instruction[0] == "dec") {
            registers[instruction[1][0] - 'a'] -= 1;
        } else if (instruction[0] == "jnz" && value(registers, instruction[1]) != 0) {
            i += value(registers, instruction[2]);
            continue;
        }
        i += 1;
    }
    return registers[0];
}

int main(int argc, char** argv) {
    for (const string& line : read_lines(argv[1])) program.push_back(split(line));

    cout << "Part 1 res: " << run(0) << '\n';
    cout << "Part 2 res: " << run(1) << '\n';
}
