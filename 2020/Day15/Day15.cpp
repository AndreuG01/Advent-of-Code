#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

vector<int> numbers;

int number_spoken(int turns) {
    // last_turn[n] = the last turn n was spoken, without the most recent number.
    // A number can't be higher than the turns, so a vector is faster than a map
    vector<int> last_turn(max(turns, *max_element(numbers.begin(), numbers.end()) + 1), 0);
    for (size_t i = 0; i + 1 < numbers.size(); i++) last_turn[numbers[i]] = i + 1;
    int last = numbers.back();
    for (int turn = numbers.size(); turn < turns; turn++) {
        int spoken = last_turn[last] ? turn - last_turn[last] : 0;
        last_turn[last] = turn;
        last = spoken;
    }
    return last;
}

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    string value;
    while (getline(file, value, ',')) numbers.push_back(stoi(value));

    cout << "Part 1 res: " << number_spoken(2020) << endl;
    cout << "Part 2 res: " << number_spoken(30000000) << endl;
}
