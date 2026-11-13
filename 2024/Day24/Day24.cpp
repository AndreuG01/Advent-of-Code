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

struct Gate {
    string a, op, b;
};
typedef map<string, Gate> Gates;

map<string, ll> wires;
Gates gates;
vector<string> x_wires;
string last_z;

ll operation(const string& op, ll a, ll b) {
    if (op == "AND") return a & b;
    if (op == "OR") return a | b;
    return a ^ b;
}

ll value(const string& wire) {
    // There are no loops, so a wire's value can be worked out by first working
    // out the inputs of the gate that drives it
    if (!wires.count(wire)) {
        const Gate& gate = gates[wire];
        ll a = value(gate.a), b = value(gate.b);
        wires[wire] = operation(gate.op, a, b);
    }
    return wires[wire];
}

bool is_input(const string& wire) {
    return wire[0] == 'x' || wire[0] == 'y';
}

bool first_bit(const string& a, const string& b) {
    return (a == "x00" && b == "y00") || (a == "y00" && b == "x00");
}

set<string> find_suspects() {
    // wire -> operations of the gates that read it
    map<string, set<string>> readers;
    for (auto& [out, gate] : gates) {
        readers[gate.a].insert(gate.op);
        readers[gate.b].insert(gate.op);
    }

    set<string> suspects;
    for (auto& [out, gate] : gates) {
        const string &a = gate.a, &op = gate.op, &b = gate.b;
        bool is_z = out[0] == 'z';
        // Every output bit is an XOR except the last one, which is the final carry
        if (is_z && out != last_z && op != "XOR") suspects.insert(out);
        if (out == last_z && op != "OR") suspects.insert(out);
        // An XOR of two internal wires can only be the one producing a z bit
        if (op == "XOR" && !is_input(a) && !is_z) suspects.insert(out);
        // The partial sum of x_i and y_i has to go into the XOR of the next level
        if (op == "XOR" && is_input(a) && !first_bit(a, b) && !readers[out].count("XOR")) suspects.insert(out);
        // Both carry halves are only combined by an OR (except bit 0, whose
        // carry goes straight into bit 1)
        if (op == "AND" && !first_bit(a, b) && readers[out] != set<string>{"OR"}) suspects.insert(out);
    }
    return suspects;
}

string wire_name(char prefix, int i) {
    return string(1, prefix) + (i < 10 ? "0" : "") + to_string(i);
}

// A bad swap can create a loop, which a correct adder never has: -1 reports it
ll evaluate(const Gates& gates, map<string, ll>& values, const string& wire, int depth) {
    auto found = values.find(wire);
    if (found != values.end()) return found->second;
    if (depth > (int)gates.size()) return -1;
    const Gate& gate = gates.at(wire);
    ll a = evaluate(gates, values, gate.a, depth + 1);
    if (a < 0) return -1;
    ll b = evaluate(gates, values, gate.b, depth + 1);
    if (b < 0) return -1;
    return values[wire] = operation(gate.op, a, b);
}

ll add(const Gates& gates, ll x, ll y) {
    map<string, ll> values;
    for (size_t i = 0; i < x_wires.size(); i++) {
        values[wire_name('x', i)] = x >> i & 1;
        values[wire_name('y', i)] = y >> i & 1;
    }
    ll total = 0;
    for (size_t i = 0; i <= x_wires.size(); i++) {
        ll bit = evaluate(gates, values, wire_name('z', i), 0);
        if (bit < 0) return -1;
        total |= bit << i;
    }
    return total;
}

bool adds_correctly(const Gates& gates) {
    mt19937_64 rng(0);
    ll limit = (1LL << x_wires.size()) - 1;
    vector<pair<ll, ll>> tests = {{limit, 1}, {limit, limit}, {0, 0}};
    for (int i = 0; i < 30; i++) {
        ll x = rng() & limit, y = rng() & limit;
        tests.push_back({x, y});
    }
    for (auto [x, y] : tests) {
        if (add(gates, x, y) != x + y) return false;
    }
    return true;
}

// Tries every way of splitting the wires into pairs, swapping them on top of the circuit
bool some_pairing_works(vector<string> items, const Gates& swapped) {
    if (items.empty()) return adds_correctly(swapped);
    string first = items[0];
    items.erase(items.begin());
    for (size_t i = 0; i < items.size(); i++) {
        vector<string> rest = items;
        string other = rest[i];
        rest.erase(rest.begin() + i);
        Gates next = swapped;
        next[first] = swapped.at(other);
        next[other] = swapped.at(first);
        if (some_pairing_works(rest, next)) return true;
    }
    return false;
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    bool reading_values = true;
    for (const string& line : file_content) {
        if (line.empty()) {
            reading_values = false;
        } else if (reading_values) {
            vector<string> parts = split(line);  // "x00: 1"
            wires[parts[0].substr(0, parts[0].size() - 1)] = stoll(parts[1]);
        } else {
            vector<string> parts = split(line);  // "x00 AND y00 -> z00"
            gates[parts[4]] = {parts[0], parts[1], parts[2]};
        }
    }

    // z00 is the least significant bit
    int z_count = 0;
    ll part_1_res = 0;
    for (auto& [wire, gate] : gates) {
        if (wire[0] == 'z') {
            part_1_res |= value(wire) << stoi(wire.substr(1));
            z_count++;
        }
    }
    cout << "Part 1 res: " << part_1_res << '\n';

    // Part 2: the circuit should be a ripple-carry adder, where every bit i > 0
    // is built from the same five gates:
    //   x_i XOR y_i -> partial          x_i AND y_i -> direct carry
    //   partial XOR carry_in -> z_i     partial AND carry_in -> chained carry
    //   direct carry OR chained carry -> carry_out
    // A swapped output wire breaks that pattern, so look for gates whose output
    // isn't used the way its type requires.
    for (auto& [wire, wire_value] : wires) {
        if (wire[0] == 'x') x_wires.push_back(wire);
    }
    last_z = wire_name('z', x_wires.size());

    // An adder has one output bit per input bit plus the final carry; the
    // examples don't, so there's nothing to fix in them
    if (z_count != (int)x_wires.size() + 1) {
        cout << "Part 2: this circuit isn't an adder\n";
        return 0;
    }

    set<string> suspects_set = find_suspects();
    vector<string> suspects(suspects_set.begin(), suspects_set.end());

    // Double check the suspects by finding the swaps that make it add correctly
    if (some_pairing_works(suspects, gates)) {
        string part_2_res;
        for (const string& wire : suspects) {
            if (!part_2_res.empty()) part_2_res += ",";
            part_2_res += wire;
        }
        cout << "Part 2 res: " << part_2_res << '\n';
    } else {
        cout << "Part 2: no pairing of the suspicious wires makes the circuit add correctly\n";
    }
}
