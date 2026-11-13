#include <fstream>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

vector<string> grid;

long long count_trees(int right, int down) {
    long long trees = 0;
    size_t col = 0;
    for (size_t row = 0; row < grid.size(); row += down) {
        if (grid[row][col % grid[row].size()] == '#') trees++;  // the pattern repeats to the right
        col += right;
    }
    return trees;
}

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    string line;
    while (getline(file, line)) {
        if (!line.empty()) grid.push_back(line);
    }

    long long part_1_res = count_trees(3, 1);
    long long part_2_res = 1;

    vector<pair<int, int>> slopes = {{1, 1}, {3, 1}, {5, 1}, {7, 1}, {1, 2}};
    for (auto [right, down] : slopes) part_2_res *= count_trees(right, down);

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
