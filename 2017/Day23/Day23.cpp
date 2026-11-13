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

vector<vector<string>> program;

ll value_of(map<string, ll>& registers, const string& operand) {
    return isalpha((unsigned char)operand[0]) ? registers[operand] : stoll(operand);
}

pair<map<string, ll>, int> run(ll a, int stop) {
    map<string, ll> registers;
    registers["a"] = a;
    int position = 0;
    int mul_count = 0;
    while (position >= 0 && position < (int)program.size() && position != stop) {
        const vector<string>& instruction = program[position];
        const string& name = instruction[0];
        const string& x = instruction[1];
        ll y = value_of(registers, instruction[2]);
        if (name == "set") {
            registers[x] = y;
        } else if (name == "sub") {
            registers[x] -= y;
        } else if (name == "mul") {
            registers[x] *= y;
            mul_count++;
        } else if (name == "jnz" && value_of(registers, x) != 0) {
            position += y;
            continue;
        }
        position++;
    }
    return {registers, mul_count};
}

bool is_prime(ll number) {
    for (ll divisor = 2; divisor * divisor <= number; divisor++) {
        if (number % divisor == 0) return false;
    }
    return true;
}

int main(int argc, char** argv) {
    for (const string& line : read_lines(argv[1])) program.push_back(split(line));

    int part_1_res = run(0, -1).second;
    int part_2_res = 0;

    // Part 2: the first 8 instructions set b and c. The rest is two slow nested loops
    // that set f to 0 when b is not prime, then add 1 to h and move b forward until it
    // reaches c. So h ends as the count of non primes from b to c, in jumps of the
    // value in the instruction before the last ("sub b -17").
    map<string, ll> registers = run(1, 8).first;
    ll jump = -stoll(program[program.size() - 2][2]);
    for (ll number = registers["b"]; number <= registers["c"]; number += jump) {
        if (!is_prime(number)) part_2_res++;
    }

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
