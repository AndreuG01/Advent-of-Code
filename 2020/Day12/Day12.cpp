#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

void turn_right(int& x, int& y, int degrees) {
    for (int i = 0; i < degrees / 90; i++) {
        int old_x = x;
        x = y;
        y = -old_x;
    }
}

// Moves x and y in the direction of a N, S, E or W action
bool move(char action, int value, int& x, int& y) {
    switch (action) {
        case 'N': y += value; return true;
        case 'S': y -= value; return true;
        case 'E': x += value; return true;
        case 'W': x -= value; return true;
    }
    return false;
}

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    vector<pair<char, int>> instructions;
    string line;
    while (file >> line) instructions.push_back({line[0], stoi(line.substr(1))});

    // Part 1: (d_x, d_y) is the direction the ship is facing
    int x = 0, y = 0;
    int d_x = 1, d_y = 0;
    for (auto [action, value] : instructions) {
        if (move(action, value, x, y)) continue;
        if (action == 'F') {
            x += d_x * value;
            y += d_y * value;
        } else {
            turn_right(d_x, d_y, action == 'R' ? value : 360 - value);
        }
    }
    int part_1_res = abs(x) + abs(y);

    // Part 2: the same, but N, S, E and W move the waypoint (w_x, w_y)
    x = 0;
    y = 0;
    int w_x = 10, w_y = 1;
    for (auto [action, value] : instructions) {
        if (move(action, value, w_x, w_y)) continue;
        if (action == 'F') {
            x += w_x * value;
            y += w_y * value;
        } else {
            turn_right(w_x, w_y, action == 'R' ? value : 360 - value);
        }
    }
    int part_2_res = abs(x) + abs(y);

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
