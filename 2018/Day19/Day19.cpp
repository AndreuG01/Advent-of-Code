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

struct Instruction {
    string name;
    ll a, b, c;
};

int ip_register;
vector<Instruction> program;

ll sum_of_divisors(ll number) {
    ll total = 0;
    for (ll i = 1; i <= number; i++) {
        if (number % i == 0) total += i;
    }
    return total;
}

ll run(ll first_register) {
    Registers registers = {first_register, 0, 0, 0, 0, 0};
    ll ip = 0;
    ll steps = 0;
    while (0 <= ip && ip < (ll)program.size()) {
        // The program jumps to the end to prepare a number, comes back to
        // instruction 1 and then adds up the divisors of that number with two
        // nested loops: far too slow to run, so do it directly
        if (ip == 1 && steps > 1) return sum_of_divisors(*max_element(registers.begin(), registers.end()));

        registers[ip_register] = ip;
        const Instruction& instruction = program[ip];
        registers[instruction.c] = operate(instruction.name, registers, instruction.a, instruction.b);
        ip = registers[ip_register] + 1;
        steps++;
    }
    return registers[0];
}

int main(int argc, char** argv) {
    vector<string> lines = read_lines(argv[1]);
    ip_register = numbers_in(lines[0])[0];
    for (size_t i = 1; i < lines.size(); i++) {
        vector<ll> numbers = numbers_in(lines[i]);
        program.push_back({lines[i].substr(0, 4), numbers[0], numbers[1], numbers[2]});
    }

    cout << "Part 1 res: " << run(0) << endl;
    cout << "Part 2 res: " << run(1) << endl;
}
