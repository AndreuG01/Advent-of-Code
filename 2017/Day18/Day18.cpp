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

vector<vector<string>> program;

struct Program {
    map<string, ll> registers;
    ll position = 0;
    deque<ll> queue;
    int sent = 0;
};

ll value_of(map<string, ll>& registers, const string& operand) {
    return isalpha((unsigned char)operand[0]) ? registers[operand] : stoll(operand);
}

ll recover_frequency() {
    map<string, ll> registers;
    ll position = 0;
    ll last_sound = 0;
    while (position >= 0 && position < (ll)program.size()) {
        const vector<string>& instruction = program[position];
        const string& name = instruction[0];
        const string& x = instruction[1];
        ll y = instruction.size() > 2 ? value_of(registers, instruction[2]) : 0;
        if (name == "snd") {
            last_sound = value_of(registers, x);
        } else if (name == "set") {
            registers[x] = y;
        } else if (name == "add") {
            registers[x] += y;
        } else if (name == "mul") {
            registers[x] *= y;
        } else if (name == "mod") {
            registers[x] = (registers[x] % y + y) % y;
        } else if (name == "rcv") {
            if (value_of(registers, x) != 0) return last_sound;
        } else if (name == "jgz" && value_of(registers, x) > 0) {
            position += y;
            continue;
        }
        position++;
    }
    return last_sound;
}

int run_until_blocked(Program& me, Program& other) {
    int executed = 0;
    while (me.position >= 0 && me.position < (ll)program.size()) {
        const vector<string>& instruction = program[me.position];
        const string& name = instruction[0];
        const string& x = instruction[1];
        ll y = instruction.size() > 2 ? value_of(me.registers, instruction[2]) : 0;
        if (name == "snd") {
            other.queue.push_back(value_of(me.registers, x));
            me.sent++;
        } else if (name == "set") {
            me.registers[x] = y;
        } else if (name == "add") {
            me.registers[x] += y;
        } else if (name == "mul") {
            me.registers[x] *= y;
        } else if (name == "mod") {
            me.registers[x] = (me.registers[x] % y + y) % y;
        } else if (name == "rcv") {
            if (me.queue.empty()) return executed;  // wait for the other program
            me.registers[x] = me.queue.front();
            me.queue.pop_front();
        } else if (name == "jgz" && value_of(me.registers, x) > 0) {
            me.position += y;
            executed++;
            continue;
        }
        me.position++;
        executed++;
    }
    return executed;
}

int main(int argc, char** argv) {
    for (const string& line : read_lines(argv[1])) program.push_back(split(line));

    ll part_1_res = recover_frequency();

    // Take turns until neither program can move: that is the deadlock
    Program program_0, program_1;
    program_0.registers["p"] = 0;
    program_1.registers["p"] = 1;
    while (run_until_blocked(program_0, program_1) + run_until_blocked(program_1, program_0) > 0) {
    }
    int part_2_res = program_1.sent;

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
