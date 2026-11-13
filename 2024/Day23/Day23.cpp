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

typedef set<string> Group;

map<string, Group> connections;
vector<Group> cliques;

Group intersection(const Group& a, const Group& b) {
    Group res;
    set_intersection(a.begin(), a.end(), b.begin(), b.end(), inserter(res, res.begin()));
    return res;
}

// Bron-Kerbosch builds every maximal group by extending the current one with
// candidates connected to all its members. Picking a pivot avoids trying
// candidates that would only lead to groups already found through the pivot.
void bron_kerbosch(Group group, Group candidates, Group excluded) {
    if (candidates.empty() && excluded.empty()) {
        cliques.push_back(group);
        return;
    }
    string pivot;
    size_t pivot_neighbours = 0;
    bool first = true;
    for (const Group& nodes : {candidates, excluded}) {
        for (const string& node : nodes) {
            size_t neighbours = intersection(connections[node], candidates).size();
            if (first || neighbours > pivot_neighbours) {
                pivot = node;
                pivot_neighbours = neighbours;
                first = false;
            }
        }
    }

    Group to_try;
    set_difference(candidates.begin(), candidates.end(), connections[pivot].begin(), connections[pivot].end(), inserter(to_try, to_try.begin()));
    for (const string& node : to_try) {
        Group extended = group;
        extended.insert(node);
        bron_kerbosch(extended, intersection(candidates, connections[node]), intersection(excluded, connections[node]));
        candidates.erase(node);
        excluded.insert(node);
    }
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    for (const string& line : file_content) {
        vector<string> parts = split(line, '-');
        connections[parts[0]].insert(parts[1]);
        connections[parts[1]].insert(parts[0]);
    }

    // For every computer, any two of its neighbours that are also connected to
    // each other form a triangle with it. Only looking at triangles in
    // alphabetical order removes the duplicates found from each of the three corners.
    int part_1_res = 0;
    for (auto& [computer, neighbours] : connections) {
        for (const string& a : neighbours) {
            for (const string& b : neighbours) {
                if (computer < a && a < b && connections[a].count(b)) {
                    if (computer[0] == 't' || a[0] == 't' || b[0] == 't') part_1_res++;
                }
            }
        }
    }
    cout << "Part 1 res: " << part_1_res << '\n';

    // Part 2: the LAN party is the largest group where everyone is connected to
    // everyone else (the maximum clique)
    Group computers;
    for (auto& [computer, neighbours] : connections) computers.insert(computer);
    bron_kerbosch({}, computers, {});

    Group lan_party;
    for (const Group& clique : cliques) {
        if (clique.size() > lan_party.size()) lan_party = clique;
    }

    string part_2_res;
    for (const string& computer : lan_party) {
        if (!part_2_res.empty()) part_2_res += ",";
        part_2_res += computer;
    }
    cout << "Part 2 res: " << part_2_res << '\n';
}
