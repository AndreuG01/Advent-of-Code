#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

using Direction = pair<int, int>;

vector<string> file_content;
int num_rows, num_cols;

vector<Direction> next_directions(char tile, Direction direction) {
    auto [row_dir, col_dir] = direction;
    if (tile == '/') return {{-col_dir, -row_dir}};
    if (tile == '\\') return {{col_dir, row_dir}};
    if (tile == '|' && col_dir != 0) return {{-1, 0}, {1, 0}};
    if (tile == '-' && row_dir != 0) return {{0, -1}, {0, 1}};
    return {direction};
}

// Bit of a direction in the seen grid
int direction_bit(Direction direction) {
    if (direction.first == -1) return 1;
    if (direction.first == 1) return 2;
    return direction.second == -1 ? 4 : 8;
}

struct Beam {
    int row, col;
    Direction direction;
};

long energized(int start_row, int start_col, Direction start_direction) {
    vector<vector<int>> seen(num_rows, vector<int>(num_cols, 0));
    vector<Beam> beams = {{start_row, start_col, start_direction}};
    while (!beams.empty()) {
        Beam beam = beams.back();
        beams.pop_back();
        if (beam.row < 0 || beam.row >= num_rows || beam.col < 0 || beam.col >= num_cols) continue;
        int bit = direction_bit(beam.direction);
        if (seen[beam.row][beam.col] & bit) continue;
        seen[beam.row][beam.col] |= bit;
        for (Direction new_direction : next_directions(file_content[beam.row][beam.col], beam.direction)) {
            beams.push_back({beam.row + new_direction.first, beam.col + new_direction.second, new_direction});
        }
    }

    long res = 0;
    for (auto& row : seen) {
        for (int tile : row) {
            if (tile != 0) res++;
        }
    }
    return res;
}

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    string line;
    while (getline(file, line)) {
        if (!line.empty()) file_content.push_back(line);
    }
    num_rows = file_content.size();
    num_cols = file_content[0].size();

    long part_1_res = energized(0, 0, {0, 1});

    // Part 2: the beam can enter from any edge tile, heading away from that edge
    long part_2_res = 0;
    for (int row = 0; row < num_rows; row++) {
        part_2_res = max({part_2_res, energized(row, 0, {0, 1}), energized(row, num_cols - 1, {0, -1})});
    }
    for (int col = 0; col < num_cols; col++) {
        part_2_res = max({part_2_res, energized(0, col, {1, 0}), energized(num_rows - 1, col, {-1, 0})});
    }

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
