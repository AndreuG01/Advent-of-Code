#include <fstream>
#include <iostream>
#include <set>
#include <vector>

using namespace std;

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    vector<long long> entries;
    long long value;
    while (file >> value) entries.push_back(value);
    set<long long> seen(entries.begin(), entries.end());

    long long part_1_res = 0;
    long long part_2_res = 0;

    // For each entry, the one that completes 2020 is known: just check if it exists
    for (size_t i = 0; i < entries.size(); i++) {
        long long a = entries[i];
        if (seen.count(2020 - a)) part_1_res = a * (2020 - a);
        for (size_t j = i + 1; j < entries.size(); j++) {
            long long b = entries[j];
            if (seen.count(2020 - a - b)) part_2_res = a * b * (2020 - a - b);
        }
    }

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
