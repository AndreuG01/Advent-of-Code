#include <algorithm>
#include <array>
#include <cstdint>
#include <cmath>
#include <cstring>
#include <deque>
#include <fstream>
#include <functional>
#include <iostream>
#include <map>
#include <numeric>
#include <queue>
#include <random>
#include <regex>
#include <set>
#include <sstream>
#include <string>
#include <tuple>
#include <vector>
using namespace std;

typedef long long ll;

string read_text(const char* path) {
    ifstream file(path);
    stringstream buffer;
    buffer << file.rdbuf();
    string text = buffer.str();
    while (!text.empty() && isspace((unsigned char)text.back())) text.pop_back();
    return text;
}

vector<string> read_lines(const char* path) {
    stringstream text(read_text(path));
    vector<string> lines;
    string line;
    while (getline(text, line)) lines.push_back(line);
    return lines;
}

vector<string> split(const string& s, char sep = ' ') {
    vector<string> parts;
    stringstream stream(s);
    string part;
    while (getline(stream, part, sep)) parts.push_back(part);
    return parts;
}

int num_elves;

int steal_from_next() {
    deque<int> elves;
    for (int i = 1; i <= num_elves; i++) elves.push_back(i);
    while (elves.size() > 1) {
        elves.push_back(elves.front());  // the current elf goes to the back
        elves.pop_front();
        elves.pop_front();  // and the next one leaves
    }
    return elves[0];
}

int steal_from_across() {
    // Two halves: the current elf is the front of left, the one across is the
    // front of right. Removing from a deque's middle would be far too slow
    deque<int> left, right;
    for (int i = 1; i <= num_elves / 2; i++) left.push_back(i);
    for (int i = num_elves / 2 + 1; i <= num_elves; i++) right.push_back(i);
    while (!left.empty()) {
        right.pop_front();
        right.push_back(left.front());
        left.pop_front();
        // The current elf moved to the other side: balance the halves again
        if (right.size() > left.size() + 1) {
            left.push_back(right.front());
            right.pop_front();
        }
    }
    return right[0];
}

int main(int argc, char** argv) {
    num_elves = stoi(read_text(argv[1]));

    cout << "Part 1 res: " << steal_from_next() << '\n';
    cout << "Part 2 res: " << steal_from_across() << '\n';
}
