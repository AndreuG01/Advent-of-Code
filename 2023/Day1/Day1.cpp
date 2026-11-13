#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    vector<string> digits = {"one", "two", "three", "four", "five", "six", "seven", "eight", "nine"};

    long part_1_res = 0;
    long part_2_res = 0;

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        vector<int> nums_1;
        vector<int> nums_2;
        for (size_t pos = 0; pos < line.size(); pos++) {
            if (isdigit(line[pos])) {
                nums_1.push_back(line[pos] - '0');
                nums_2.push_back(line[pos] - '0');
            }
            for (size_t digit = 0; digit < digits.size(); digit++) {
                if (line.compare(pos, digits[digit].size(), digits[digit]) == 0) {
                    nums_2.push_back(digit + 1);
                }
            }
        }
        if (!nums_1.empty()) part_1_res += nums_1.front() * 10 + nums_1.back();
        if (!nums_2.empty()) part_2_res += nums_2.front() * 10 + nums_2.back();
    }

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
