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

// Taking any of these ends the game
const set<string> dangerous = {"infinite loop", "molten lava", "photons", "giant electromagnet", "escape pod"};
const map<string, string> opposite = {{"north", "south"}, {"south", "north"}, {"east", "west"}, {"west", "east"}};

Intcode* droid;

string send(const string& command = "") {
    if (!command.empty()) {
        for (char c : command) droid->inputs.push_back(c);
        droid->inputs.push_back('\n');
    }
    droid->run();
    string text;
    for (ll value : droid->outputs) text += (char)value;
    droid->outputs.clear();
    return text;
}

struct Room {
    string name;
    vector<string> doors;
    vector<string> items;
};

Room parse_room(const string& text) {
    Room room;
    vector<string>* section = &room.doors;
    stringstream stream(text);
    string line;
    while (getline(stream, line)) {
        if (line.rfind("== ", 0) == 0) room.name = line.substr(3, line.size() - 6);
        else if (line == "Doors here lead:") section = &room.doors;
        else if (line == "Items here:") section = &room.items;
        else if (line.rfind("- ", 0) == 0) section->push_back(line.substr(2));
    }
    return room;
}

set<string> visited;
vector<string> carried;
vector<string> checkpoint_path;
string floor_direction;

void explore(const string& text, vector<string> path) {
    // Walks every room picking up everything safe, and comes back
    Room room = parse_room(text);
    visited.insert(room.name);
    for (const string& item : room.items) {
        if (!dangerous.count(item)) {
            send("take " + item);
            carried.push_back(item);
        }
    }
    if (room.name == "Security Checkpoint") {
        // The only door that isn't the way back goes to the floor that weighs us
        checkpoint_path = path;
        for (const string& door : room.doors) {
            if (door != opposite.at(path.back())) floor_direction = door;
        }
        return;
    }
    for (const string& door : room.doors) {
        if (!path.empty() && door == opposite.at(path.back())) continue;
        string next_room = send(door);
        if (!visited.count(parse_room(next_room).name)) {
            vector<string> next_path = path;
            next_path.push_back(door);
            explore(next_room, next_path);
        }
        send(opposite.at(door));
    }
}

int main(int argc, char** argv) {
    Intcode computer(parse_program(read_text(argv[1])));
    droid = &computer;

    explore(send(), {});
    for (const string& direction : checkpoint_path) send(direction);

    // Try every combination of items on the floor
    for (const string& item : carried) send("drop " + item);
    string part_1_res = "0";
    int holding = 0;
    for (int combination = 0; combination < (1 << carried.size()); combination++) {
        for (size_t i = 0; i < carried.size(); i++) {
            bool wanted = combination >> i & 1, held = holding >> i & 1;
            if (held && !wanted) send("drop " + carried[i]);
            if (wanted && !held) send("take " + carried[i]);
        }
        holding = combination;
        string text = send(floor_direction);
        size_t found = text.find("typing ");
        if (found != string::npos) {
            stringstream stream(text.substr(found + 7));
            stream >> part_1_res;
            break;
        }
    }

    // Part 2 has no puzzle: its star only needs the other 49 stars
    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: Merry Christmas" << '\n';
}
