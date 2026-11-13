#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <utility>

using namespace std;

typedef pair<int, int> Tile;

// Hexagons fit in a normal grid if ne and sw are diagonals of it
const map<string, Tile> DIRECTIONS = {{"e", {1, 0}}, {"w", {-1, 0}}, {"ne", {1, -1}}, {"nw", {0, -1}}, {"se", {0, 1}}, {"sw", {-1, 1}}};

Tile find_tile(const string& line) {
    int x = 0, y = 0;
    size_t i = 0;
    while (i < line.size()) {
        // n and s always go with the next letter
        string step = line.substr(i, line[i] == 'n' || line[i] == 's' ? 2 : 1);
        x += DIRECTIONS.at(step).first;
        y += DIRECTIONS.at(step).second;
        i += step.size();
    }
    return {x, y};
}

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    set<Tile> black;
    string line;
    while (file >> line) {
        Tile tile = find_tile(line);
        if (!black.erase(tile)) black.insert(tile);  // flips the tile
    }

    int part_1_res = black.size();

    // Part 2: only the black tiles are stored, and each one adds 1 to its neighbours
    for (int day = 0; day < 100; day++) {
        map<Tile, int> counts;
        for (auto [x, y] : black) {
            for (auto& [name, direction] : DIRECTIONS) counts[{x + direction.first, y + direction.second}]++;
        }
        set<Tile> new_black;
        for (auto& [tile, count] : counts) {
            if (count == 2 || (count == 1 && black.count(tile))) new_black.insert(tile);
        }
        black = new_black;
    }
    int part_2_res = black.size();

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
