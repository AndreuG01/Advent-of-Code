#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

// rules[colour] = list of (amount, inner colour)
map<string, vector<pair<int, string>>> rules;
map<string, bool> memo;

bool contains_gold(const string& colour) {
    auto found = memo.find(colour);
    if (found != memo.end()) return found->second;
    bool res = false;
    for (auto& [amount, inner] : rules[colour]) {
        if (inner == "shiny gold" || contains_gold(inner)) res = true;
    }
    memo[colour] = res;
    return res;
}

long long bags_inside(const string& colour) {
    long long res = 0;
    for (auto& [amount, inner] : rules[colour]) res += amount * (1 + bags_inside(inner));
    return res;
}

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        // e.g. "light red bags contain 1 bright white bag, 2 muted yellow bags."
        stringstream stream(line);
        string adjective, colour, word;
        stream >> adjective >> colour >> word >> word;  // skips "bags contain"
        string outer = adjective + " " + colour;
        rules[outer] = {};

        string amount;
        while (stream >> amount && amount != "no") {
            stream >> adjective >> colour >> word;  // word is "bag," or "bags."
            rules[outer].push_back({stoi(amount), adjective + " " + colour});
        }
    }

    int part_1_res = 0;
    vector<string> colours;
    for (auto& [colour, inner] : rules) colours.push_back(colour);
    for (auto& colour : colours) {
        if (contains_gold(colour)) part_1_res++;
    }
    long long part_2_res = bags_inside("shiny gold");

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
