#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    int part_1_res = 0;
    int part_2_res = 0;

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        // e.g. "1-3 a: abcde"
        int low, high;
        char dash, letter, colon;
        string password;
        stringstream stream(line);
        stream >> low >> dash >> high >> letter >> colon >> password;

        int count = std::count(password.begin(), password.end(), letter);
        if (low <= count && count <= high) part_1_res++;
        // The positions start at 1, and exactly one of them can have the letter
        if ((password[low - 1] == letter) != (password[high - 1] == letter)) part_2_res++;
    }

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
