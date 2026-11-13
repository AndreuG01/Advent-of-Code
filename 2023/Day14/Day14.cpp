#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace std;

using Grid = vector<string>;

void tilt_north(Grid& grid) {
    for (size_t col = 0; col < grid[0].size(); col++) {
        size_t free = 0;  // First row a rock rolling north can reach
        for (size_t row = 0; row < grid.size(); row++) {
            if (grid[row][col] == '#') {
                free = row + 1;
            } else if (grid[row][col] == 'O') {
                grid[row][col] = '.';
                grid[free][col] = 'O';
                free++;
            }
        }
    }
}

// Clockwise: after this, the old west side is the new north side
Grid rotate_grid(const Grid& grid) {
    size_t num_rows = grid.size();
    Grid res(grid[0].size(), string(num_rows, ' '));
    for (size_t i = 0; i < num_rows; i++) {
        for (size_t j = 0; j < grid[0].size(); j++) res[j][num_rows - 1 - i] = grid[i][j];
    }
    return res;
}

long total_load(const Grid& grid) {
    long res = 0;
    for (size_t i = 0; i < grid.size(); i++) {
        res += count(grid[i].begin(), grid[i].end(), 'O') * (grid.size() - i);
    }
    return res;
}

Grid spin_cycle(Grid grid) {
    for (int i = 0; i < 4; i++) {  // North, west, south and east
        tilt_north(grid);
        grid = rotate_grid(grid);
    }
    return grid;
}

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    Grid file_content;
    string line;
    while (getline(file, line)) {
        if (!line.empty()) file_content.push_back(line);
    }

    Grid grid = file_content;
    tilt_north(grid);
    long part_1_res = total_load(grid);

    // The platform ends up repeating itself, so only the position in the loop matters
    long total_cycles = 1000000000;
    long part_2_res = 0;
    grid = file_content;
    map<Grid, long> seen;
    vector<long> loads;
    long cycle = 0;
    while (true) {
        auto found = seen.find(grid);
        if (found != seen.end()) {
            long start = found->second;
            long loop_length = cycle - start;
            part_2_res = loads[start + (total_cycles - start) % loop_length];
            break;
        }
        seen[grid] = cycle;
        loads.push_back(total_load(grid));
        grid = spin_cycle(grid);
        cycle++;
    }

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
