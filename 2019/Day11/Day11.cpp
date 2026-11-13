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

const map<string, char> FONT = {
    {".##.#..##..######..##..#", 'A'}, {"###.#..####.#..##..####.", 'B'}, {".##.#..##...#...#..#.##.", 'C'},
    {"#####...###.#...#...####", 'E'}, {"#####...###.#...#...#...", 'F'}, {".##.#..##...#.###..#.###", 'G'},
    {"#..##..######..##..##..#", 'H'}, {".###..#...#...#...#..###", 'I'}, {"..##...#...#...##..#.##.", 'J'},
    {"#..##.#.##..#.#.#.#.#..#", 'K'}, {"#...#...#...#...#...####", 'L'}, {".##.#..##..##..##..#.##.", 'O'},
    {"###.#..##..####.#...#...", 'P'}, {"###.#..##..####.#.#.#..#", 'R'}, {".####...#....##....####.", 'S'},
    {"#..##..##..##..##..#.##.", 'U'}, {"#...#....#.#..#...#...#.", 'Y'}, {"####...#..#..#..#...####", 'Z'},
};

string read_letters(const vector<string>& image) {
    // Letters are 4 wide and 6 tall, with 1 empty column between them
    string letters;
    for (size_t start = 0; start < image[0].size(); start += 5) {
        string shape;
        for (const string& row : image) {
            for (size_t column = start; column < start + 4; column++) shape += column < row.size() ? row[column] : '.';
        }
        if (shape.find('#') == string::npos) continue;
        auto found = FONT.find(shape);
        letters += found == FONT.end() ? '?' : found->second;
    }
    return letters;
}

map<pair<int, int>, ll> paint(const vector<ll>& program, ll start_colour) {
    Intcode robot(program);
    map<pair<int, int>, ll> panels;
    panels[{0, 0}] = start_colour;
    int x = 0, y = 0;
    int dx = 0, dy = -1;
    while (!robot.halted) {
        robot.inputs.push_back(panels.count({x, y}) ? panels[{x, y}] : 0);
        robot.run();
        ll colour = robot.outputs[robot.outputs.size() - 2];
        ll turn = robot.outputs.back();
        panels[{x, y}] = colour;
        // y grows downwards
        int old_dx = dx;
        if (turn == 1) {
            dx = -dy;
            dy = old_dx;
        } else {
            dx = dy;
            dy = -old_dx;
        }
        x += dx;
        y += dy;
    }
    return panels;
}

int main(int argc, char** argv) {
    vector<ll> program = parse_program(read_text(argv[1]));

    size_t part_1_res = paint(program, 0).size();

    map<pair<int, int>, ll> panels = paint(program, 1);
    int min_x = INT32_MAX, min_y = INT32_MAX, max_x = INT32_MIN;
    for (const auto& [panel, colour] : panels) {
        if (colour != 1) continue;
        min_x = min(min_x, panel.first);
        min_y = min(min_y, panel.second);
        max_x = max(max_x, panel.first);
    }
    vector<string> image;
    for (int y = min_y; y < min_y + 6; y++) {
        string row;
        for (int x = min_x; x <= max_x; x++) row += panels.count({x, y}) && panels[{x, y}] == 1 ? '#' : '.';
        image.push_back(row);
    }
    string part_2_res = read_letters(image);

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
