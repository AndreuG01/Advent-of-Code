#include <fstream>
#include <iostream>
#include <set>
#include <string>

using namespace std;

int seat_id(const string& boarding_pass) {
    // Each letter halves the range, so the pass is just a binary number
    // and row * 8 + column is that same number
    int res = 0;
    for (char c : boarding_pass) res = res * 2 + (c == 'B' || c == 'R' ? 1 : 0);
    return res;
}

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    set<int> seats;
    string line;
    while (file >> line) seats.insert(seat_id(line));

    int part_1_res = *seats.rbegin();
    int part_2_res = 0;

    for (int seat = *seats.begin(); seat < *seats.rbegin(); seat++) {
        if (!seats.count(seat) && seats.count(seat - 1) && seats.count(seat + 1)) part_2_res = seat;
    }

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
