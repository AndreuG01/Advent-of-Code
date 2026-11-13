#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

using Step = pair<char, long>;

// Shoelace formula for the area inside the path, and Pick's theorem to add the
// outer half of the trench
long lagoon_size(const vector<Step>& plan) {
    long row = 0, col = 0, area = 0, perimeter = 0;
    for (auto [direction, meters] : plan) {
        long new_row = row + (direction == 'D' ? meters : direction == 'U' ? -meters : 0);
        long new_col = col + (direction == 'R' ? meters : direction == 'L' ? -meters : 0);
        area += row * new_col - new_row * col;
        perimeter += meters;
        row = new_row;
        col = new_col;
    }
    return labs(area) / 2 + perimeter / 2 + 1;
}

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    vector<Step> plan;
    vector<Step> hex_plan;

    char direction;
    long meters;
    string color;
    while (file >> direction >> meters >> color) {
        plan.push_back({direction, meters});
        // Part 2: (#70c710) means 0x70c71 meters in direction 0
        hex_plan.push_back({"RDLU"[color[7] - '0'], stol(color.substr(2, 5), nullptr, 16)});
    }

    cout << "Part 1 res: " << lagoon_size(plan) << endl;
    cout << "Part 2 res: " << lagoon_size(hex_plan) << endl;
}
