#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

struct Rule {
    int category;  // Position in "xmas", -1 for the last rule of a workflow
    char op;
    long value;
    string target;
};

const string categories = "xmas";
map<string, vector<Rule>> workflows;

using Ranges = array<pair<long, long>, 4>;  // lowest and highest of each category

bool is_accepted(const array<long, 4>& part) {
    string name = "in";
    while (name != "A" && name != "R") {
        for (const Rule& rule : workflows[name]) {
            if (rule.category == -1
                || (rule.op == '<' && part[rule.category] < rule.value)
                || (rule.op == '>' && part[rule.category] > rule.value)) {
                name = rule.target;
                break;
            }
        }
    }
    return name == "A";
}

long count_accepted(const string& name, Ranges ranges) {
    if (name == "R") return 0;
    if (name == "A") {
        long res = 1;
        for (auto [low, high] : ranges) res *= high - low + 1;
        return res;
    }

    long res = 0;
    for (const Rule& rule : workflows[name]) {
        if (rule.category == -1) {
            res += count_accepted(rule.target, ranges);
            break;
        }

        auto [low, high] = ranges[rule.category];
        pair<long, long> matching, rest;
        if (rule.op == '<') {
            matching = {low, min(high, rule.value - 1)};
            rest = {max(low, rule.value), high};
        } else {
            matching = {max(low, rule.value + 1), high};
            rest = {low, min(high, rule.value)};
        }

        if (matching.first <= matching.second) {
            Ranges new_ranges = ranges;
            new_ranges[rule.category] = matching;
            res += count_accepted(rule.target, new_ranges);
        }
        if (rest.first > rest.second) break;
        ranges[rule.category] = rest;
    }
    return res;
}

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    string line;
    while (getline(file, line) && !line.empty()) {
        size_t brace = line.find('{');
        string name = line.substr(0, brace);
        istringstream rules_text(line.substr(brace + 1, line.size() - brace - 2));
        string rule;
        while (getline(rules_text, rule, ',')) {
            size_t colon = rule.find(':');
            if (colon == string::npos) {
                workflows[name].push_back({-1, ' ', 0, rule});
            } else {
                int category = categories.find(rule[0]);
                workflows[name].push_back({category, rule[1], stol(rule.substr(2, colon - 2)), rule.substr(colon + 1)});
            }
        }
    }

    long part_1_res = 0;
    while (getline(file, line)) {
        if (line.empty()) continue;
        array<long, 4> part;
        istringstream ratings(line.substr(1, line.size() - 2));
        string rating;
        while (getline(ratings, rating, ',')) part[categories.find(rating[0])] = stol(rating.substr(2));

        if (is_accepted(part)) part_1_res += part[0] + part[1] + part[2] + part[3];
    }

    long part_2_res = count_accepted("in", {{{1, 4000}, {1, 4000}, {1, 4000}, {1, 4000}}});

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
