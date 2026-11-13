#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

// Dynamic programming: ways[pos][group] = ways to place combinations[group:] in arrangement[pos:]
long count_arrangements(const string& arrangement, const vector<int>& combinations) {
    int length = arrangement.size();
    int groups = combinations.size();
    vector<vector<long>> ways(length + 2, vector<long>(groups + 1, 0));
    ways[length][groups] = 1;
    ways[length + 1][groups] = 1;

    for (int pos = length - 1; pos >= 0; pos--) {
        for (int group = groups; group >= 0; group--) {
            long res = 0;
            if (arrangement[pos] != '#') res += ways[pos + 1][group];  // This spring can be operational

            if (arrangement[pos] != '.' && group < groups) {  // A group can start here
                int end = pos + combinations[group];
                bool fits = end <= length && arrangement.substr(pos, end - pos).find('.') == string::npos;
                if (fits && (end == length || arrangement[end] != '#')) {
                    res += ways[end + 1][group + 1];  // One operational spring after the group
                }
            }
            ways[pos][group] = res;
        }
    }
    return ways[0][0];
}

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    long part1_res = 0;
    long part2_res = 0;

    string arrangement, groups;
    while (file >> arrangement >> groups) {
        vector<int> combinations;
        istringstream stream(groups);
        string num;
        while (getline(stream, num, ',')) combinations.push_back(stoi(num));

        part1_res += count_arrangements(arrangement, combinations);

        // Part 2: five copies of the row, joined by ?
        string unfolded = arrangement;
        vector<int> unfolded_combinations = combinations;
        for (int i = 0; i < 4; i++) {
            unfolded += "?" + arrangement;
            unfolded_combinations.insert(unfolded_combinations.end(), combinations.begin(), combinations.end());
        }
        part2_res += count_arrangements(unfolded, unfolded_combinations);
    }

    cout << "Part 1 res: " << part1_res << endl;
    cout << "Part 2 res: " << part2_res << endl;
}
