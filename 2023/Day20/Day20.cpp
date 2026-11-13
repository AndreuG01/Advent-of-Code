#include <deque>
#include <fstream>
#include <iostream>
#include <map>
#include <numeric>
#include <sstream>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

using namespace std;

map<string, char> types;  // name -> '%', '&' or 'b'
map<string, vector<string>> destinations;
map<string, bool> flip_flops;
map<string, map<string, bool>> memory_of;

// rx is fed by a single conjunction: it gets a low pulse when all the inputs of that
// conjunction send a high pulse at once. Each input does so with its own period
string feeder;
map<string, long> first_high;  // input of the feeder -> first button press in which it sends a high pulse

// Returns the number of low and high pulses sent
pair<long, long> push_button(long press) {
    long low = 0, high = 0;
    deque<tuple<string, string, bool>> queue = {{"button", "broadcaster", false}};
    while (!queue.empty()) {
        auto [source, name, pulse] = queue.front();
        queue.pop_front();
        if (pulse) {
            high++;
            if (name == feeder && !first_high.count(source)) first_high[source] = press;
        } else {
            low++;
        }

        if (!types.count(name)) continue;  // An untyped module, like output

        bool new_pulse;
        if (types[name] == 'b') {
            new_pulse = pulse;
        } else if (types[name] == '%') {
            if (pulse) continue;
            flip_flops[name] = !flip_flops[name];
            new_pulse = flip_flops[name];
        } else {
            memory_of[name][source] = pulse;
            bool all_high = true;
            for (auto& [input, value] : memory_of[name]) all_high = all_high && value;
            new_pulse = !all_high;
        }

        for (const string& target : destinations[name]) queue.push_back({name, target, new_pulse});
    }
    return {low, high};
}

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        size_t arrow = line.find(" -> ");
        string name = line.substr(0, arrow);
        if (name == "broadcaster") {
            types[name] = 'b';
        } else {
            types[name.substr(1)] = name[0];
            name = name.substr(1);
        }

        istringstream targets(line.substr(arrow + 4));
        string target;
        while (getline(targets, target, ',')) {
            destinations[name].push_back(target.substr(target[0] == ' ' ? 1 : 0));
        }
    }

    for (auto& [name, type] : types) {
        if (type == '%') flip_flops[name] = false;
        if (type == '&') memory_of[name] = {};
    }
    for (auto& [name, targets] : destinations) {
        for (const string& target : targets) {
            if (memory_of.count(target)) memory_of[target][name] = false;
            if (target == "rx") feeder = name;
        }
    }

    long total_low = 0, total_high = 0;
    for (long press = 1; press <= 1000; press++) {
        auto [low, high] = push_button(press);
        total_low += low;
        total_high += high;
    }
    long part_1_res = total_low * total_high;

    // The examples have no rx module
    long part_2_res = 0;
    if (!feeder.empty()) {
        long press = 1000;
        while (first_high.size() < memory_of[feeder].size()) {
            press++;
            push_button(press);
        }
        part_2_res = 1;
        for (auto& [input, value] : first_high) part_2_res = lcm(part_2_res, value);
    }

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
