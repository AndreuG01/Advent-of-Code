#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using namespace std;

// Each cube is stored as one number, with a coordinate every 6 bits,
// so moving to a neighbour is just adding a number. The cubes never go
// further than 6 from the input, so the coordinates fit
const int BASE = 64;
const int CENTRE = 16;

vector<string> lines;

int boot(int dimensions) {
    // Only the active cubes are stored, because the grid is infinite
    unordered_set<int> active;
    int z_w_centre = 0;
    int weight = BASE * BASE;
    for (int i = 2; i < dimensions; i++) {
        z_w_centre += CENTRE * weight;
        weight *= BASE;
    }
    for (size_t y = 0; y < lines.size(); y++) {
        for (size_t x = 0; x < lines[y].size(); x++) {
            if (lines[y][x] == '#') active.insert(x + CENTRE + (y + CENTRE) * BASE + z_w_centre);
        }
    }

    vector<int> offsets = {0};
    weight = 1;
    for (int i = 0; i < dimensions; i++) {
        vector<int> new_offsets;
        for (int offset : offsets) {
            for (int step = -1; step <= 1; step++) new_offsets.push_back(offset + step * weight);
        }
        offsets = new_offsets;
        weight *= BASE;
    }

    for (int cycle = 0; cycle < 6; cycle++) {
        // Every active cube adds 1 to all its neighbours
        unordered_map<int, int> counts;
        for (int cube : active) {
            for (int offset : offsets) {
                if (offset != 0) counts[cube + offset]++;
            }
        }
        unordered_set<int> new_active;
        for (auto [cube, count] : counts) {
            if (count == 3 || (count == 2 && active.count(cube))) new_active.insert(cube);
        }
        active = new_active;
    }

    return active.size();
}

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    string line;
    while (file >> line) lines.push_back(line);

    cout << "Part 1 res: " << boot(3) << endl;
    cout << "Part 2 res: " << boot(4) << endl;
}
