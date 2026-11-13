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

vector<string> view;

bool is_scaffold(int x, int y) {
    return 0 <= y && y < (int)view.size() && 0 <= x && x < (int)view[y].size() && view[y][x] != '.';
}

vector<string> find_path() {
    // Walk straight for as long as possible, then turn to the only way left
    int x = 0, y = 0;
    for (size_t row = 0; row < view.size(); row++) {
        for (size_t column = 0; column < view[row].size(); column++) {
            if (view[row][column] == '^') {
                x = column;
                y = row;
            }
        }
    }
    int dx = 0, dy = -1;
    vector<string> path;
    while (true) {
        // y grows downwards
        int left_x = dy, left_y = -dx;
        int right_x = -dy, right_y = dx;
        char turn;
        if (is_scaffold(x + left_x, y + left_y)) {
            turn = 'L';
            dx = left_x;
            dy = left_y;
        } else if (is_scaffold(x + right_x, y + right_y)) {
            turn = 'R';
            dx = right_x;
            dy = right_y;
        } else {
            return path;
        }
        int steps = 0;
        while (is_scaffold(x + dx, y + dy)) {
            x += dx;
            y += dy;
            steps++;
        }
        path.push_back(string(1, turn) + "," + to_string(steps));
    }
}

string join(const vector<string>& parts) {
    string text;
    for (size_t i = 0; i < parts.size(); i++) text += (i ? "," : "") + parts[i];
    return text;
}

bool compress(const vector<string>& path, size_t position, vector<string>& routine, vector<vector<string>>& functions) {
    // Tries every way of splitting the path in at most 3 functions of 20 characters
    if (position == path.size()) return true;
    if (routine.size() == 10) return false;
    for (size_t i = 0; i < functions.size(); i++) {
        const vector<string>& function = functions[i];
        if (position + function.size() <= path.size() && equal(function.begin(), function.end(), path.begin() + position)) {
            routine.push_back(string(1, "ABC"[i]));
            if (compress(path, position + function.size(), routine, functions)) return true;
            routine.pop_back();
        }
    }
    if (functions.size() < 3) {
        for (size_t end = position + 1; end <= path.size(); end++) {
            vector<string> function(path.begin() + position, path.begin() + end);
            if (join(function).size() > 20) break;
            routine.push_back(string(1, "ABC"[functions.size()]));
            functions.push_back(function);
            if (compress(path, end, routine, functions)) return true;
            functions.pop_back();
            routine.pop_back();
        }
    }
    return false;
}

int main(int argc, char** argv) {
    vector<ll> program = parse_program(read_text(argv[1]));

    Intcode camera(program);
    camera.run();
    string text;
    for (ll value : camera.outputs) text += (char)value;
    stringstream stream(text);
    string line;
    while (getline(stream, line)) {
        if (!line.empty()) view.push_back(line);
    }

    int part_1_res = 0;
    for (int y = 0; y < (int)view.size(); y++) {
        for (int x = 0; x < (int)view[y].size(); x++) {
            if (is_scaffold(x, y) && is_scaffold(x + 1, y) && is_scaffold(x - 1, y) && is_scaffold(x, y + 1) && is_scaffold(x, y - 1)) {
                part_1_res += x * y;
            }
        }
    }

    vector<string> routine;
    vector<vector<string>> functions;
    compress(find_path(), 0, routine, functions);
    string commands = join(routine) + "\n";
    for (const vector<string>& function : functions) commands += join(function) + "\n";
    commands += "n\n";

    Intcode robot(program);
    robot.memory[0] = 2;
    for (char c : commands) robot.inputs.push_back(c);
    robot.run();
    ll part_2_res = robot.outputs.back();

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
