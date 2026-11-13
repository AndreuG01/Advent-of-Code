#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

using namespace std;

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    vector<array<int, 6>> bricks;
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        array<int, 6> brick;
        sscanf(line.c_str(), "%d,%d,%d~%d,%d,%d", &brick[0], &brick[1], &brick[2], &brick[3], &brick[4], &brick[5]);
        bricks.push_back(brick);
    }

    // Lowest bricks first, so each one falls onto bricks that have already settled
    stable_sort(bricks.begin(), bricks.end(), [](auto& a, auto& b) { return min(a[2], a[5]) < min(b[2], b[5]); });

    // (x, y) -> (height of the highest cube, brick it belongs to)
    map<pair<int, int>, pair<int, int>> heights;
    vector<set<int>> supported_by(bricks.size());  // supported_by[i] = bricks that hold brick i
    vector<vector<int>> supports(bricks.size());  // supports[i] = bricks that brick i holds

    for (size_t i = 0; i < bricks.size(); i++) {
        auto [x1, y1, z1, x2, y2, z2] = bricks[i];
        vector<pair<int, int>> columns;
        for (int x = min(x1, x2); x <= max(x1, x2); x++) {
            for (int y = min(y1, y2); y <= max(y1, y2); y++) columns.push_back({x, y});
        }

        int floor = 0;
        for (auto& column : columns) {
            if (heights.count(column)) floor = max(floor, heights[column].first);
        }

        for (auto& column : columns) {
            if (heights.count(column) && heights[column].first == floor) supported_by[i].insert(heights[column].second);
        }
        for (int brick : supported_by[i]) supports[brick].push_back(i);

        int top = floor + abs(z2 - z1) + 1;
        for (auto& column : columns) heights[column] = {top, (int)i};
    }

    long part_1_res = 0;
    long part_2_res = 0;

    // A brick is safe if everything it holds has another support
    for (size_t i = 0; i < bricks.size(); i++) {
        bool safe = true;
        for (int brick : supports[i]) {
            if (supported_by[brick].size() <= 1) safe = false;
        }
        if (safe) part_1_res++;
    }

    // Part 2: bricks are in falling order, so one pass finds everything that falls
    for (size_t i = 0; i < bricks.size(); i++) {
        vector<bool> fallen(bricks.size(), false);
        fallen[i] = true;
        for (size_t j = i + 1; j < bricks.size(); j++) {
            bool falls = !supported_by[j].empty();
            for (int brick : supported_by[j]) falls = falls && fallen[brick];
            if (falls) {
                fallen[j] = true;
                part_2_res++;
            }
        }
    }

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
