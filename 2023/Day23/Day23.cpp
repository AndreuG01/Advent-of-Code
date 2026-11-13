#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

using namespace std;

using Pos = pair<int, int>;

vector<string> file_content;
int num_rows, num_cols;
Pos start, finish;

const vector<Pos> all_directions = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

vector<Pos> neighbours(Pos pos, bool use_slopes) {
    char tile = file_content[pos.first][pos.second];
    vector<Pos> directions = all_directions;
    if (use_slopes) {
        if (tile == '^') directions = {{-1, 0}};
        if (tile == 'v') directions = {{1, 0}};
        if (tile == '<') directions = {{0, -1}};
        if (tile == '>') directions = {{0, 1}};
    }

    vector<Pos> res;
    for (auto [row_dir, col_dir] : directions) {
        int new_row = pos.first + row_dir;
        int new_col = pos.second + col_dir;
        if (0 <= new_row && new_row < num_rows && 0 <= new_col && new_col < num_cols
            && file_content[new_row][new_col] != '#') {
            res.push_back({new_row, new_col});
        }
    }
    return res;
}

using Graph = vector<vector<pair<int, int>>>;  // Junction -> (junction, length)

// The map is made of long corridors: keep only the junctions and the length of the
// corridors between them. The start is junction 0 and the end is junction 1
Graph build_graph(bool use_slopes) {
    vector<Pos> junctions = {start, finish};
    for (int row = 0; row < num_rows; row++) {
        for (int col = 0; col < num_cols; col++) {
            if (file_content[row][col] != '#' && neighbours({row, col}, false).size() > 2) {
                junctions.push_back({row, col});
            }
        }
    }

    map<Pos, int> ids;
    for (size_t i = 0; i < junctions.size(); i++) ids[junctions[i]] = i;

    Graph graph(junctions.size());
    for (size_t i = 0; i < junctions.size(); i++) {
        for (Pos first : neighbours(junctions[i], use_slopes)) {
            Pos previous = junctions[i];
            Pos pos = first;
            int length = 1;
            bool blocked = false;
            while (!ids.count(pos)) {
                vector<Pos> options;
                for (Pos option : neighbours(pos, use_slopes)) {
                    if (option != previous) options.push_back(option);
                }
                if (options.empty()) {
                    blocked = true;  // A slope going against us
                    break;
                }
                previous = pos;
                pos = options[0];
                length++;
            }
            if (!blocked) graph[i].push_back({ids[pos], length});
        }
    }
    return graph;
}

// -1 when the end cannot be reached from here
int search(const Graph& graph, int pos, vector<bool>& visited) {
    if (pos == 1) return 0;
    int best = -1;
    visited[pos] = true;
    for (auto [neighbour, length] : graph[pos]) {
        if (!visited[neighbour]) {
            int res = search(graph, neighbour, visited);
            if (res != -1 && res + length > best) best = res + length;
        }
    }
    visited[pos] = false;
    return best;
}

int longest_hike(const Graph& graph) {
    vector<bool> visited(graph.size(), false);
    return search(graph, 0, visited);
}

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    string line;
    while (getline(file, line)) {
        if (!line.empty()) file_content.push_back(line);
    }
    num_rows = file_content.size();
    num_cols = file_content[0].size();

    start = {0, (int)file_content[0].find('.')};
    finish = {num_rows - 1, (int)file_content.back().find('.')};

    cout << "Part 1 res: " << longest_hike(build_graph(true)) << endl;
    cout << "Part 2 res: " << longest_hike(build_graph(false)) << endl;
}
