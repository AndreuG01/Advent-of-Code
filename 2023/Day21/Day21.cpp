#include <fstream>
#include <iostream>
#include <set>
#include <string>
#include <utility>
#include <vector>

using namespace std;

using Pos = pair<long, long>;

vector<string> file_content;
long num_rows, num_cols;
Pos start;

const vector<Pos> directions = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

long wrapped(long value, long size) {
    return (value % size + size) % size;
}

// The map repeats forever, and the frontier grows in a regular way: the plots
// reachable every two map widths follow a quadratic. Walks until the second
// differences settle, then extends the sequence up to the target
long infinite_counts(long target) {
    long period = 2 * num_rows;
    long remainder = target % period;

    set<Pos> visited = {start};
    vector<Pos> frontier = {start};
    long reached[2] = {1, 0};  // Plots first reached at an even and at an odd number of steps
    vector<long> values;
    long step = 0;
    while (true) {
        if (step % period == remainder) {
            values.push_back(reached[step % 2]);
            if (step == target) return values.back();
            size_t size = values.size();
            if (size >= 5) {
                vector<long> first_diffs, second_diffs;
                for (size_t i = 0; i + 1 < size; i++) first_diffs.push_back(values[i + 1] - values[i]);
                for (size_t i = 0; i + 1 < first_diffs.size(); i++) second_diffs.push_back(first_diffs[i + 1] - first_diffs[i]);
                size_t last = second_diffs.size() - 1;
                if (second_diffs[last] == second_diffs[last - 1] && second_diffs[last] == second_diffs[last - 2]) {
                    long remaining = (target - step) / period;
                    return values.back() + remaining * first_diffs.back()
                         + second_diffs[last] * remaining * (remaining + 1) / 2;
                }
            }
        }

        step++;
        vector<Pos> new_frontier;
        for (auto [row, col] : frontier) {
            for (auto [row_dir, col_dir] : directions) {
                Pos new_pos = {row + row_dir, col + col_dir};
                if (file_content[wrapped(new_pos.first, num_rows)][wrapped(new_pos.second, num_cols)] == '#') continue;
                if (visited.insert(new_pos).second) new_frontier.push_back(new_pos);
            }
        }
        reached[step % 2] += new_frontier.size();
        frontier = new_frontier;
    }
}

int main(int argc, char* argv[]) {
    string path = argv[1];
    ifstream file(path);
    string line;
    while (getline(file, line)) {
        if (!line.empty()) file_content.push_back(line);
    }
    num_rows = file_content.size();
    num_cols = file_content[0].size();

    for (long i = 0; i < num_rows; i++) {
        size_t found = file_content[i].find('S');
        if (found != string::npos) start = {i, (long)found};
    }

    // The example asks for 6 steps instead of 64
    bool example = path.find("example") != string::npos;
    long steps = example ? 6 : 64;

    set<Pos> reachable = {start};
    for (long i = 0; i < steps; i++) {
        set<Pos> new_reachable;
        for (auto [row, col] : reachable) {
            for (auto [row_dir, col_dir] : directions) {
                long new_row = row + row_dir;
                long new_col = col + col_dir;
                if (0 <= new_row && new_row < num_rows && 0 <= new_col && new_col < num_cols
                    && file_content[new_row][new_col] != '#') {
                    new_reachable.insert({new_row, new_col});
                }
            }
        }
        reachable = new_reachable;
    }

    long part_1_res = reachable.size();

    // The example gives the result for 5000 steps
    long part_2_res = infinite_counts(example ? 5000 : 26501365);

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
