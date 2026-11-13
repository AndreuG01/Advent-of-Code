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

typedef pair<int, int> Point;

const int DX[] = {0, 0, 0, -1, 1};
const int DY[] = {0, -1, 1, 0, 0};
const int OPPOSITE[] = {0, 2, 1, 4, 3};

Intcode* droid;
set<Point> open_cells = {{0, 0}};
Point oxygen;

ll send(int command) {
    droid->inputs.push_back(command);
    droid->run();
    return droid->outputs.back();
}

void explore(int x, int y) {
    // Depth first, walking back after every open cell, to know the whole map
    for (int command = 1; command <= 4; command++) {
        Point cell = {x + DX[command], y + DY[command]};
        if (open_cells.count(cell)) continue;
        ll status = send(command);
        if (status == 0) continue;
        open_cells.insert(cell);
        if (status == 2) oxygen = cell;
        explore(cell.first, cell.second);
        send(OPPOSITE[command]);
    }
}

map<Point, int> distances_from(Point start) {
    map<Point, int> distances = {{start, 0}};
    deque<Point> queue = {start};
    while (!queue.empty()) {
        Point current = queue.front();
        queue.pop_front();
        for (int command = 1; command <= 4; command++) {
            Point cell = {current.first + DX[command], current.second + DY[command]};
            if (open_cells.count(cell) && !distances.count(cell)) {
                distances[cell] = distances[current] + 1;
                queue.push_back(cell);
            }
        }
    }
    return distances;
}

int main(int argc, char** argv) {
    Intcode computer(parse_program(read_text(argv[1])));
    droid = &computer;

    explore(0, 0);
    int part_1_res = distances_from({0, 0})[oxygen];
    int part_2_res = 0;
    for (const auto& [cell, distance] : distances_from(oxygen)) part_2_res = max(part_2_res, distance);

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
