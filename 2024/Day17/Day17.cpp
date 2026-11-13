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

vector<ll> program;

vector<ll> run(ll register_a, ll register_b, ll register_c) {
    auto combo = [&](ll operand) {
        if (operand == 4) return register_a;
        if (operand == 5) return register_b;
        if (operand == 6) return register_c;
        return operand;
    };
    auto divide = [&](ll operand) {
        ll shift = combo(operand);
        return shift >= 63 ? 0 : register_a >> shift;
    };

    size_t instruction_counter = 0;
    vector<ll> outputs;
    while (instruction_counter < program.size()) {
        ll opcode = program[instruction_counter];
        ll operand = program[instruction_counter + 1];
        if (opcode == 0) {
            register_a = divide(operand);
        } else if (opcode == 1) {
            register_b ^= operand;
        } else if (opcode == 2) {
            register_b = combo(operand) % 8;
        } else if (opcode == 3) {
            if (register_a != 0) {
                instruction_counter = operand;
                continue;
            }
        } else if (opcode == 4) {
            register_b ^= register_c;
        } else if (opcode == 5) {
            outputs.push_back(combo(operand) % 8);
        } else if (opcode == 6) {
            register_b = divide(operand);
        } else if (opcode == 7) {
            register_c = divide(operand);
        }
        instruction_counter += 2;
    }
    return outputs;
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    ll register_a = stoll(split(file_content[0], ':')[1].substr(1));
    ll register_b = stoll(split(file_content[1], ':')[1].substr(1));
    ll register_c = stoll(split(file_content[2], ':')[1].substr(1));
    for (const string& num : split(split(file_content[4], ':')[1].substr(1), ',')) program.push_back(stoll(num));

    string part_1_res;
    for (ll val : run(register_a, register_b, register_c)) {
        if (!part_1_res.empty()) part_1_res += ",";
        part_1_res += to_string(val);
    }
    cout << "Part 1 res: " << part_1_res << '\n';

    // Part 2: the program is a loop that outputs one value and then divides A by
    // 8 (adv 3) until A is 0. So the last output only depends on the highest 3
    // bits of A, the one before it on the next 3 bits, and so on. Build A from
    // the end of the program backwards, 3 bits at a time, keeping every value
    // whose output matches the tail of the program seen so far.
    vector<ll> candidates = {0};
    for (int i = program.size() - 1; i >= 0; i--) {
        vector<ll> tail(program.begin() + i, program.end());
        vector<ll> next_candidates;
        for (ll candidate : candidates) {
            for (ll bits = 0; bits < 8; bits++) {
                if (run(candidate * 8 + bits, register_b, register_c) == tail) next_candidates.push_back(candidate * 8 + bits);
            }
        }
        candidates = next_candidates;
    }

    ll part_2_res = 0;
    for (ll a : candidates) {
        if (a > 0 && (part_2_res == 0 || a < part_2_res)) part_2_res = a;
    }
    if (part_2_res > 0) {
        cout << "Part 2 res: " << part_2_res << '\n';
    } else {
        cout << "Part 2: no value of A makes this program output itself\n";
    }
}
