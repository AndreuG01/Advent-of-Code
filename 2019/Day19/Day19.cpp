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

vector<ll> parse_program(const string& text) {
    vector<ll> program;
    for (const string& value : split(text, ',')) program.push_back(stoll(value));
    return program;
}

struct Intcode {
    vector<ll> memory;
    ll ip = 0;
    ll base = 0;
    deque<ll> inputs;
    vector<ll> outputs;
    bool halted = false;

    Intcode(const vector<ll>& program) : memory(program) {}

    ll get(ll address) const {
        return address < (ll)memory.size() ? memory[address] : 0;
    }

    void set(ll address, ll value) {
        if (address >= (ll)memory.size()) memory.resize(address + 1, 0);
        memory[address] = value;
    }

    ll address(int offset) const {
        // The digits above the opcode give the mode of each parameter
        static const ll powers[] = {1, 10, 100, 1000, 10000};
        ll mode = get(ip) / powers[offset + 1] % 10;
        if (mode == 0) return get(ip + offset);
        if (mode == 1) return ip + offset;
        return base + get(ip + offset);
    }

    void run() {
        // Runs until the program halts, or until it needs an input it doesn't have
        while (true) {
            ll opcode = get(ip) % 100;
            if (opcode == 99) {
                halted = true;
                return;
            }
            if (opcode == 3 && inputs.empty()) return;
            if (opcode == 1 || opcode == 2 || opcode == 7 || opcode == 8) {
                ll a = get(address(1));
                ll b = get(address(2));
                ll value;
                if (opcode == 1) value = a + b;
                else if (opcode == 2) value = a * b;
                else if (opcode == 7) value = a < b;
                else value = a == b;
                set(address(3), value);
                ip += 4;
            } else if (opcode == 3) {
                set(address(1), inputs.front());
                inputs.pop_front();
                ip += 2;
            } else if (opcode == 4) {
                outputs.push_back(get(address(1)));
                ip += 2;
            } else if (opcode == 5 || opcode == 6) {
                bool condition = get(address(1)) != 0;
                if (condition == (opcode == 5)) ip = get(address(2));
                else ip += 3;
            } else if (opcode == 9) {
                base += get(address(1));
                ip += 2;
            }
        }
    }
};

vector<ll> program;

bool in_beam(ll x, ll y) {
    Intcode drone(program);
    drone.inputs.push_back(x);
    drone.inputs.push_back(y);
    drone.run();
    return drone.outputs.back() == 1;
}

int main(int argc, char** argv) {
    program = parse_program(read_text(argv[1]));

    int part_1_res = 0;
    for (int x = 0; x < 50; x++) {
        for (int y = 0; y < 50; y++) part_1_res += in_beam(x, y);
    }

    // Follow the lower edge of the beam. The square fits when the corner 99 to the
    // right and 99 up from that edge is still in the beam
    ll part_2_res = 0;
    ll x = 0, y = 100;
    while (true) {
        while (!in_beam(x, y)) x++;
        if (in_beam(x + 99, y - 99)) {
            part_2_res = x * 10000 + y - 99;
            break;
        }
        y++;
    }

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
