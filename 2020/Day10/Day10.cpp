#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <vector>

using namespace std;

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    vector<int> adapters = {0};  // the outlet
    int value;
    while (file >> value) adapters.push_back(value);
    sort(adapters.begin(), adapters.end());
    adapters.push_back(adapters.back() + 3);  // the device

    long long ones = 0;
    long long threes = 0;
    for (size_t i = 1; i < adapters.size(); i++) {
        int difference = adapters[i] - adapters[i - 1];
        if (difference == 1) ones++;
        if (difference == 3) threes++;
    }
    long long part_1_res = ones * threes;

    // Part 2: the ways to reach an adapter are the sum of the ways to reach
    // the adapters up to 3 jolts below it
    map<int, long long> ways = {{0, 1}};
    for (size_t i = 1; i < adapters.size(); i++) {
        long long total = 0;
        for (int step = 1; step <= 3; step++) {
            auto found = ways.find(adapters[i] - step);
            if (found != ways.end()) total += found->second;
        }
        ways[adapters[i]] = total;
    }
    long long part_2_res = ways[adapters.back()];

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
