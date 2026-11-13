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

struct Reaction {
    ll quantity;
    vector<pair<ll, string>> needed;
};

map<string, Reaction> reactions;

ll ore_for(ll fuel) {
    ll ore = 0;
    map<string, ll> leftovers;
    vector<pair<ll, string>> pending = {{fuel, "FUEL"}};
    while (!pending.empty()) {
        auto [amount, chemical] = pending.back();
        pending.pop_back();
        if (chemical == "ORE") {
            ore += amount;
            continue;
        }
        ll used = min(amount, leftovers[chemical]);
        leftovers[chemical] -= used;
        amount -= used;
        if (amount == 0) continue;
        const Reaction& reaction = reactions[chemical];
        ll times = (amount + reaction.quantity - 1) / reaction.quantity;
        leftovers[chemical] += times * reaction.quantity - amount;
        for (const auto& [ingredient_amount, ingredient] : reaction.needed) {
            pending.push_back({ingredient_amount * times, ingredient});
        }
    }
    return ore;
}

int main(int argc, char** argv) {
    for (const string& line : read_lines(argv[1])) {
        size_t arrow = line.find(" => ");
        vector<string> result = split(line.substr(arrow + 4));
        Reaction reaction{stoll(result[0]), {}};
        stringstream ingredients(line.substr(0, arrow));
        string amount, name;
        while (ingredients >> amount >> name) {
            if (name.back() == ',') name.pop_back();
            reaction.needed.push_back({stoll(amount), name});
        }
        reactions[result[1]] = reaction;
    }

    ll part_1_res = ore_for(1);

    // The ore grows with the fuel, so binary search the most fuel we can pay for
    ll available = 1000000000000;
    ll low = 1, high = available;
    while (low < high) {
        ll middle = (low + high + 1) / 2;
        if (ore_for(middle) <= available) low = middle;
        else high = middle - 1;
    }
    ll part_2_res = low;

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
