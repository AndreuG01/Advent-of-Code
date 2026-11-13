#include <deque>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

map<string, set<string>> graph_map;
using Wire = pair<string, string>;

// Shortest path that respects the wires already used in that direction
map<string, string> find_path(const string& source, const string& target, const set<Wire>& used) {
    map<string, string> previous = {{source, ""}};
    deque<string> queue = {source};
    while (!queue.empty()) {
        string curr = queue.front();
        queue.pop_front();
        if (curr == target) break;
        for (const string& neighbour : graph_map[curr]) {
            if (!previous.count(neighbour) && !used.count({curr, neighbour})) {
                previous[neighbour] = curr;
                queue.push_back(neighbour);
            }
        }
    }
    return previous;
}

// Maximum flow with wires of capacity 1. If only 3 paths exist, source and target
// are on different sides of the cut, and the last search can only see the group
// of the source. Returns -1 if they are on the same side
long group_size(const string& source, const string& target) {
    set<Wire> used;
    for (int i = 0; i < 3; i++) {
        map<string, string> previous = find_path(source, target, used);
        string curr = target;
        while (previous[curr] != "") {
            string before = previous[curr];
            if (used.count({curr, before})) used.erase({curr, before});  // Going back cancels the flow
            else used.insert({before, curr});
            curr = before;
        }
    }

    map<string, string> reached = find_path(source, target, used);
    return reached.count(target) ? -1 : reached.size();
}

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        size_t colon = line.find(':');
        string name = line.substr(0, colon);
        istringstream others(line.substr(colon + 1));
        string other;
        while (others >> other) {
            graph_map[name].insert(other);
            graph_map[other].insert(name);
        }
    }

    long part_1_res = 0;
    long part_2_res = 0;

    string first = graph_map.begin()->first;
    for (auto& [target, neighbours] : graph_map) {
        if (target == first) continue;
        long size = group_size(first, target);
        if (size != -1) {
            part_1_res = size * (graph_map.size() - size);
            break;
        }
    }

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
