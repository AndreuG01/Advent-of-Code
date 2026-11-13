#include <algorithm>
#include <array>
#include <cstdint>
#include <cmath>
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

typedef vector<pair<int, int>> Pairs;  // the floors of each generator and its microchip

int num_floors;

bool is_safe(const Pairs& pairs) {
    set<int> generator_floors;
    for (const auto& [generator, chip] : pairs) generator_floors.insert(generator);
    // A chip away from its generator is fried if any other generator is there
    for (const auto& [generator, chip] : pairs) {
        if (generator != chip && generator_floors.count(chip)) return false;
    }
    return true;
}

// Each floor fits in 2 bits, which gives a small number to remember a state with
ll encode(int elevator, const Pairs& pairs) {
    ll code = elevator;
    for (const auto& [generator, chip] : pairs) code = code * 16 + generator * 4 + chip;
    return code;
}

int min_steps(Pairs pairs) {
    // Elements are interchangeable, so the state only keeps the sorted pairs of
    // floors: this is what makes the search small enough
    sort(pairs.begin(), pairs.end());
    Pairs goal_pairs(pairs.size(), {num_floors - 1, num_floors - 1});
    ll goal = encode(num_floors - 1, goal_pairs);

    set<ll> seen = {encode(0, pairs)};
    queue<tuple<int, Pairs, int>> states;
    states.push({0, pairs, 0});
    while (!states.empty()) {
        auto [elevator, current, steps] = states.front();
        states.pop();
        if (encode(elevator, current) == goal) return steps;

        // Items on this floor, as (index of the pair, 0 for generator or 1 for chip)
        vector<pair<int, int>> items;
        for (size_t i = 0; i < current.size(); i++) {
            if (current[i].first == elevator) items.push_back({i, 0});
            if (current[i].second == elevator) items.push_back({i, 1});
        }

        for (int new_floor : {elevator - 1, elevator + 1}) {
            if (new_floor < 0 || new_floor >= num_floors) continue;
            for (size_t a = 0; a < items.size(); a++) {
                for (size_t b = a; b < items.size(); b++) {  // a == b carries a single item
                    Pairs new_pairs = current;
                    for (const auto& [i, kind] : {items[a], items[b]}) {
                        (kind == 0 ? new_pairs[i].first : new_pairs[i].second) = new_floor;
                    }
                    sort(new_pairs.begin(), new_pairs.end());
                    if (is_safe(new_pairs) && seen.insert(encode(new_floor, new_pairs)).second) {
                        states.push({new_floor, new_pairs, steps + 1});
                    }
                }
            }
        }
    }
    return -1;
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);
    num_floors = file_content.size();

    map<string, pair<int, int>> elements;
    for (int floor = 0; floor < num_floors; floor++) {
        vector<string> words = split(file_content[floor]);
        for (size_t i = 0; i < words.size(); i++) {
            if (i > 0 && words[i].rfind("generator", 0) == 0) elements[words[i - 1]].first = floor;
            size_t dash = words[i].find("-compatible");
            if (dash != string::npos) elements[words[i].substr(0, dash)].second = floor;
        }
    }

    Pairs pairs;
    for (const auto& [element, floors] : elements) pairs.push_back(floors);

    int part_1_res = min_steps(pairs);
    // Part 2: two more elements, with generator and chip on the first floor
    pairs.push_back({0, 0});
    pairs.push_back({0, 0});
    int part_2_res = min_steps(pairs);

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
