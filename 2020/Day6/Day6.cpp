#include <fstream>
#include <iostream>
#include <string>

using namespace std;

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    int part_1_res = 0;
    int part_2_res = 0;

    // Counts how many people of the group answered each question
    int answers[26] = {};
    int people = 0;
    auto finish_group = [&]() {
        for (int& count : answers) {
            if (count > 0) part_1_res++;
            if (people > 0 && count == people) part_2_res++;
            count = 0;
        }
        people = 0;
    };

    string line;
    while (getline(file, line)) {
        if (line.empty()) {
            finish_group();
            continue;
        }
        people++;
        for (char c : line) answers[c - 'a']++;
    }
    finish_group();

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
