#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

vector<string> grid;
int rows, cols;
const int DIRECTIONS[8][2] = {{-1, -1}, {-1, 0}, {-1, 1}, {0, -1}, {0, 1}, {1, -1}, {1, 0}, {1, 1}};

vector<int> adjacent_seats(int row, int col) {
    vector<int> res;
    for (auto& direction : DIRECTIONS) {
        int r = row + direction[0], c = col + direction[1];
        if (0 <= r && r < rows && 0 <= c && c < cols && grid[r][c] != '.') res.push_back(r * cols + c);
    }
    return res;
}

vector<int> visible_seats(int row, int col) {
    vector<int> res;
    for (auto& direction : DIRECTIONS) {
        int r = row + direction[0], c = col + direction[1];
        while (0 <= r && r < rows && 0 <= c && c < cols) {
            if (grid[r][c] != '.') {
                res.push_back(r * cols + c);
                break;
            }
            r += direction[0];
            c += direction[1];
        }
    }
    return res;
}

int simulate(vector<int> (*neighbours_of)(int, int), int tolerance) {
    // The neighbours of a seat never change, so they are found only once
    vector<vector<int>> neighbours(rows * cols);
    vector<int> seats;
    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            if (grid[row][col] != '.') {
                seats.push_back(row * cols + col);
                neighbours[row * cols + col] = neighbours_of(row, col);
            }
        }
    }

    vector<char> occupied(rows * cols, 0);
    while (true) {
        vector<char> new_occupied(rows * cols, 0);
        for (int seat : seats) {
            int count = 0;
            for (int other : neighbours[seat]) count += occupied[other];
            if ((!occupied[seat] && count == 0) || (occupied[seat] && count < tolerance)) new_occupied[seat] = 1;
        }
        if (new_occupied == occupied) {
            int total = 0;
            for (char seat : occupied) total += seat;
            return total;
        }
        occupied = new_occupied;
    }
}

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    string line;
    while (file >> line) grid.push_back(line);
    rows = grid.size();
    cols = grid[0].size();

    int part_1_res = simulate(adjacent_seats, 4);
    int part_2_res = simulate(visible_seats, 5);

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
