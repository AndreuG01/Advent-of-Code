#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <string>

using namespace std;

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    map<string, int> max_balls = {{"red", 12}, {"green", 13}, {"blue", 14}};

    long part_1_res = 0;
    long part_2_res = 0;

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        size_t colon = line.find(':');
        int game_id = stoi(line.substr(5, colon - 5));

        // Commas and semicolons separate the same way here: only the maximums matter
        string sets = line.substr(colon + 1);
        replace(sets.begin(), sets.end(), ';', ',');
        replace(sets.begin(), sets.end(), ',', ' ');

        map<string, int> most = {{"red", 0}, {"green", 0}, {"blue", 0}};
        bool valid = true;
        istringstream items(sets);
        int num_balls;
        string color;
        while (items >> num_balls >> color) {
            most[color] = max(most[color], num_balls);
            if (num_balls > max_balls[color]) valid = false;
        }

        if (valid) part_1_res += game_id;
        part_2_res += (long)most["blue"] * most["green"] * most["red"];
    }

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
