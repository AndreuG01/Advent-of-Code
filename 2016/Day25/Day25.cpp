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

bool is_clock(ll a) {
    array<ll, 4> registers = {a, 0, 0, 0};
    int expected = 0;
    set<array<ll, 6>> seen;  // program states right after each output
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
        } else if (instruction[0] == "jnz") {
            if (value(registers, instruction[1]) != 0) {
                i += value(registers, instruction[2]);
                continue;
            }
        } else if (instruction[0] == "out") {
            if (value(registers, instruction[1]) != expected) return false;
            expected = 1 - expected;
            // Back in a state already seen: the signal repeats forever
            array<ll, 6> state = {i, expected, registers[0], registers[1], registers[2], registers[3]};
            if (!seen.insert(state).second) return true;
        }
        i += 1;
    }
    return false;
}

int main(int argc, char** argv) {
    for (const string& line : read_lines(argv[1])) program.push_back(split(line));

    ll a = 1;
    while (!is_clock(a)) a += 1;

    cout << "Part 1 res: " << a << '\n';
    cout << "Part 2 res: " << "Merry Christmas!" << '\n';
}
