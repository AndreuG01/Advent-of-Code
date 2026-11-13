#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

struct Rule {
    string field;
    int low_1, high_1, low_2, high_2;
};

bool fits(int value, const Rule& rule) {
    return (rule.low_1 <= value && value <= rule.high_1) || (rule.low_2 <= value && value <= rule.high_2);
}

vector<int> parse_ticket(const string& line) {
    vector<int> ticket;
    stringstream stream(line);
    string value;
    while (getline(stream, value, ',')) ticket.push_back(stoi(value));
    return ticket;
}

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    vector<Rule> rules;
    string line;
    while (getline(file, line) && !line.empty()) {
        // e.g. "class: 1-3 or 5-7"
        size_t colon = line.find(": ");
        Rule rule;
        rule.field = line.substr(0, colon);
        char dash;
        string word;
        stringstream stream(line.substr(colon + 2));
        stream >> rule.low_1 >> dash >> rule.high_1 >> word >> rule.low_2 >> dash >> rule.high_2;
        rules.push_back(rule);
    }

    getline(file, line);  // your ticket:
    getline(file, line);
    vector<int> my_ticket = parse_ticket(line);
    getline(file, line);  // blank line
    getline(file, line);  // nearby tickets:

    long long part_1_res = 0;
    long long part_2_res = 1;

    vector<vector<int>> valid_tickets;
    while (getline(file, line)) {
        if (line.empty()) continue;
        vector<int> ticket = parse_ticket(line);
        bool valid = true;
        for (int value : ticket) {
            if (none_of(rules.begin(), rules.end(), [&](const Rule& rule) { return fits(value, rule); })) {
                part_1_res += value;
                valid = false;
            }
        }
        if (valid) valid_tickets.push_back(ticket);
    }

    // Part 2: each field starts with the positions where all the tickets fit...
    vector<set<int>> candidates(rules.size());
    for (size_t i = 0; i < rules.size(); i++) {
        for (size_t position = 0; position < my_ticket.size(); position++) {
            bool all_fit = all_of(valid_tickets.begin(), valid_tickets.end(),
                                  [&](const vector<int>& ticket) { return fits(ticket[position], rules[i]); });
            if (all_fit) candidates[i].insert(position);
        }
    }

    // ...and a field with only one position left takes it from the others
    map<int, int> positions;
    while (positions.size() < rules.size()) {
        for (size_t i = 0; i < rules.size(); i++) {
            if (candidates[i].size() == 1) {
                int position = *candidates[i].begin();
                positions[i] = position;
                for (auto& other : candidates) other.erase(position);
            }
        }
    }

    for (auto [rule, position] : positions) {
        if (rules[rule].field.rfind("departure", 0) == 0) part_2_res *= my_ticket[position];
    }

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
