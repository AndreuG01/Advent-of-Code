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

vector<string> file_content;

bool is_register(const string& operand) {
    return operand[0] >= 'a' && operand[0] <= 'd';
}

ll value(const array<ll, 4>& registers, const string& operand) {
    return is_register(operand) ? registers[operand[0] - 'a'] : stoll(operand);
}

bool is_add_loop(const vector<vector<string>>& program, size_t i) {
    // "inc x, dec y, jnz y -2" adds y to x one by one
    if (i + 2 >= program.size()) return false;
    const auto& first = program[i];
    const auto& second = program[i + 1];
    const auto& third = program[i + 2];
    return first[0] == "inc" && second[0] == "dec" && third[0] == "jnz" && third[1] == second[1] && third[2] == "-2";
}

bool is_multiply_loop(const vector<vector<string>>& program, size_t i) {
    // "cpy b c, inc a, dec c, jnz c -2, dec d, jnz d -5" adds b to a, d times
    if (i + 5 >= program.size()) return false;
    const vector<string> names = {"cpy", "inc", "dec", "jnz", "dec", "jnz"};
    for (int j = 0; j < 6; j++) {
        if (program[i + j][0] != names[j]) return false;
    }
    return program[i][2] == program[i + 2][1] && program[i + 2][1] == program[i + 3][1] && program[i + 3][2] == "-2"
        && program[i + 4][1] == program[i + 5][1] && program[i + 5][2] == "-5";
}

vector<string> toggle(const vector<string>& instruction) {
    if (instruction.size() == 2) return {instruction[0] == "inc" ? "dec" : "inc", instruction[1]};
    return {instruction[0] == "jnz" ? "cpy" : "jnz", instruction[1], instruction[2]};
}

ll run(ll a) {
    vector<vector<string>> program;  // tgl changes it
    for (const string& line : file_content) program.push_back(split(line));

    array<ll, 4> registers = {a, 0, 0, 0};
    ll i = 0;
    while (i < (ll)program.size()) {
        if (is_multiply_loop(program, i)) {
            ll& target = registers[program[i + 1][1][0] - 'a'];
            ll& inner = registers[program[i][2][0] - 'a'];
            ll& outer = registers[program[i + 4][1][0] - 'a'];
            target += value(registers, program[i][1]) * outer;
            inner = 0;
            outer = 0;
            i += 6;
            continue;
        }

        if (is_add_loop(program, i)) {
            ll& target = registers[program[i][1][0] - 'a'];
            ll& counter = registers[program[i + 1][1][0] - 'a'];
            target += counter;
            counter = 0;
            i += 3;
            continue;
        }

        const vector<string> instruction = program[i];
        if (instruction[0] == "cpy") {
            if (is_register(instruction[2])) {  // a toggled instruction can be invalid
                registers[instruction[2][0] - 'a'] = value(registers, instruction[1]);
            }
        } else if (instruction[0] == "inc") {
            registers[instruction[1][0] - 'a'] += 1;
        } else if (instruction[0] == "dec") {
            registers[instruction[1][0] - 'a'] -= 1;
        } else if (instruction[0] == "jnz") {
            if (value(registers, instruction[1]) != 0) {
                i += value(registers, instruction[2]);
                continue;
            }
        } else if (instruction[0] == "tgl") {
            ll target = i + value(registers, instruction[1]);
            if (target >= 0 && target < (ll)program.size()) program[target] = toggle(program[target]);
        }
        i += 1;
    }
    return registers[0];
}

int main(int argc, char** argv) {
    file_content = read_lines(argv[1]);

    cout << "Part 1 res: " << run(7) << '\n';
    cout << "Part 2 res: " << run(12) << '\n';
}
