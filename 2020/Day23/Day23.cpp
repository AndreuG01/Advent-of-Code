#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

vector<int> play(const vector<int>& cups, int moves) {
    // next_cup[c] = the cup clockwise of c, so moving cups is only changing three links
    int total = cups.size();
    vector<int> next_cup(total + 1, 0);
    for (int i = 0; i < total; i++) next_cup[cups[i]] = cups[(i + 1) % total];

    int current = cups[0];
    for (int move = 0; move < moves; move++) {
        int first = next_cup[current];
        int second = next_cup[first];
        int third = next_cup[second];

        int destination = current > 1 ? current - 1 : total;
        while (destination == first || destination == second || destination == third) {
            destination = destination > 1 ? destination - 1 : total;
        }

        next_cup[current] = next_cup[third];
        next_cup[third] = next_cup[destination];
        next_cup[destination] = first;
        current = next_cup[current];
    }
    return next_cup;
}

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    string line;
    file >> line;
    vector<int> labels;
    for (char c : line) labels.push_back(c - '0');

    vector<int> next_cup = play(labels, 100);
    string part_1_res;
    for (int cup = next_cup[1]; cup != 1; cup = next_cup[cup]) part_1_res += to_string(cup);

    // Part 2: the same game with many more cups
    vector<int> cups = labels;
    for (int cup = *max_element(labels.begin(), labels.end()) + 1; cup <= 1000000; cup++) cups.push_back(cup);
    next_cup = play(cups, 10000000);
    long long part_2_res = (long long)next_cup[1] * next_cup[next_cup[1]];

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
