#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    long part1_res = 0;
    long part2_res = 0;

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        istringstream stream(line);
        vector<long> nums;
        long num;
        while (stream >> num) nums.push_back(num);

        vector<vector<long>> sequences = {nums};
        while (!all_of(sequences.back().begin(), sequences.back().end(), [](long val) { return val == 0; })) {
            vector<long> curr;
            const vector<long>& last = sequences.back();
            for (size_t i = 1; i < last.size(); i++) curr.push_back(last[i] - last[i - 1]);
            sequences.push_back(curr);
        }

        // Extrapolating forwards and backwards, from the bottom row to the top one
        long forwards = 0;
        long backwards = 0;
        for (int i = sequences.size() - 2; i >= 0; i--) {
            forwards = sequences[i].back() + forwards;
            backwards = sequences[i].front() - backwards;
        }
        part1_res += forwards;
        part2_res += backwards;
    }

    cout << "Part 1 res: " << part1_res << endl;
    cout << "Part 2 res: " << part2_res << endl;
}
