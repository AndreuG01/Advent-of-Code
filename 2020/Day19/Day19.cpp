#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

// A rule is a letter, or a list of options, each a list of rule numbers
map<int, char> letters;
map<int, vector<vector<int>>> rules;
vector<string> received;

// Returns every position where the rule can end when it starts at pos
set<size_t> match(int rule, const string& message, size_t pos) {
    if (pos >= message.size()) return {};
    if (letters.count(rule)) {
        if (message[pos] == letters[rule]) return {pos + 1};
        return {};
    }

    set<size_t> ends;
    for (const vector<int>& option : rules[rule]) {
        set<size_t> positions = {pos};
        for (int sub_rule : option) {
            set<size_t> new_positions;
            for (size_t start : positions) {
                set<size_t> found = match(sub_rule, message, start);
                new_positions.insert(found.begin(), found.end());
            }
            positions = new_positions;
        }
        ends.insert(positions.begin(), positions.end());
    }
    return ends;
}

int count_valid() {
    int res = 0;
    for (const string& message : received) {
        if (match(0, message, 0).count(message.size())) res++;
    }
    return res;
}

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    string line;
    while (getline(file, line) && !line.empty()) {
        size_t colon = line.find(": ");
        int number = stoi(line.substr(0, colon));
        string rule = line.substr(colon + 2);
        if (rule[0] == '"') {
            letters[number] = rule[1];
            continue;
        }
        rules[number] = {{}};
        stringstream stream(rule);
        string word;
        while (stream >> word) {
            if (word == "|") rules[number].push_back({});
            else rules[number].back().push_back(stoi(word));
        }
    }
    while (file >> line) received.push_back(line);

    int part_1_res = count_valid();

    // Part 2: the loops are fine, because every rule uses at least one letter
    // before going back to itself, so the matching always ends
    rules[8] = {{42}, {42, 8}};
    rules[11] = {{42, 31}, {42, 11, 31}};
    int part_2_res = count_valid();

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
