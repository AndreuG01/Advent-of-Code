#include <array>
#include <climits>
#include <fstream>
#include <functional>
#include <iostream>
#include <queue>
#include <string>
#include <vector>

using namespace std;

vector<vector<int>> grid;
int num_rows, num_cols;

// Dijkstra. After each move the crucible must turn, so the state only needs
// the position and whether the last move was horizontal or vertical
int least_heat_loss(int min_straight, int max_straight) {
    using State = array<int, 4>;  // heat, row, col, vertical
    priority_queue<State, vector<State>, greater<State>> queue;
    queue.push({0, 0, 0, 0});
    queue.push({0, 0, 0, 1});
    vector<int> best(num_rows * num_cols * 2, INT_MAX);

    while (!queue.empty()) {
        auto [heat, row, col, vertical] = queue.top();
        queue.pop();
        if (row == num_rows - 1 && col == num_cols - 1) return heat;
        int key = (row * num_cols + col) * 2 + vertical;
        if (best[key] <= heat) continue;
        best[key] = heat;

        // Turn and go straight for every allowed distance, on both sides
        for (int sign : {-1, 1}) {
            int new_heat = heat;
            for (int steps = 1; steps <= max_straight; steps++) {
                int new_row = row + (vertical ? 0 : sign * steps);
                int new_col = col + (vertical ? sign * steps : 0);
                if (new_row < 0 || new_row >= num_rows || new_col < 0 || new_col >= num_cols) break;
                new_heat += grid[new_row][new_col];
                if (steps >= min_straight) queue.push({new_heat, new_row, new_col, 1 - vertical});
            }
        }
    }
    return -1;
}

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        vector<int> row;
        for (char c : line) row.push_back(c - '0');
        grid.push_back(row);
    }
    num_rows = grid.size();
    num_cols = grid[0].size();

    cout << "Part 1 res: " << least_heat_loss(1, 3) << endl;
    cout << "Part 2 res: " << least_heat_loss(4, 10) << endl;
}
