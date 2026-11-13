#include <fstream>
#include <iostream>
#include <map>
#include <numeric>
#include <string>
#include <utility>
#include <vector>

using namespace std;

string instructions;
map<string, pair<string, string>> positions;

long solve(const vector<string>& start_nodes) {
    long res = 1;
    for (const string& node : start_nodes) {
        long num_steps = 0;
        string search_pos = node;
        while (search_pos.back() != 'Z') {
            char dir = instructions[num_steps % instructions.size()];
            search_pos = dir == 'L' ? positions[search_pos].first : positions[search_pos].second;
            num_steps++;
        }
        res = lcm(res, num_steps);
    }
    return res;
}

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    getline(file, instructions);

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        positions[line.substr(0, 3)] = {line.substr(7, 3), line.substr(12, 3)};
    }

    vector<string> part2_start;
    for (auto& [node, next] : positions) {
        if (node.back() == 'A') part2_start.push_back(node);
    }

    // The second example has no AAA node, so part 1 only runs when it exists
    long part1_res = positions.count("AAA") ? solve({"AAA"}) : 0;
    long part2_res = solve(part2_start);

    cout << "Part 1 res: " << part1_res << endl;
    cout << "Part 2 res: " << part2_res << endl;
}
