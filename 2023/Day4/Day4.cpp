#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

vector<int> numbers(const string& text) {
    istringstream stream(text);
    vector<int> res;
    int num;
    while (stream >> num) res.push_back(num);
    return res;
}

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    vector<string> lines;
    string line;
    while (getline(file, line)) {
        if (!line.empty()) lines.push_back(line);
    }

    long part_1_res = 0;
    long part_2_res = 0;
    vector<long> copies(lines.size(), 1);  // copies[i] = how many instances of card i we have

    for (size_t i = 0; i < lines.size(); i++) {
        size_t colon = lines[i].find(':');
        size_t bar = lines[i].find('|');
        vector<int> win_nums = numbers(lines[i].substr(colon + 1, bar - colon - 1));
        vector<int> my_nums = numbers(lines[i].substr(bar + 1));

        size_t points = 0;
        for (int num : my_nums) {
            if (find(win_nums.begin(), win_nums.end(), num) != win_nums.end()) points++;
        }
        if (points > 0) part_1_res += 1L << (points - 1);

        // Every instance of this card wins one copy of each of the next cards
        for (size_t j = i + 1; j < min(i + 1 + points, lines.size()); j++) {
            copies[j] += copies[i];
        }
        part_2_res += copies[i];
    }

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
