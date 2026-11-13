#include <algorithm>
#include <array>
#include <cctype>
#include <cstdint>
#include <deque>
#include <fstream>
#include <functional>
#include <iostream>
#include <map>
#include <numeric>
#include <queue>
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

// Every integer in a line, with its sign when it has one
vector<ll> numbers_in(const string& line) {
    vector<ll> numbers;
    size_t i = 0;
    while (i < line.size()) {
        bool negative = line[i] == '-' && i + 1 < line.size() && isdigit((unsigned char)line[i + 1]);
        if (isdigit((unsigned char)line[i]) || negative) {
            size_t end = i + (negative ? 1 : 0);
            ll value = 0;
            while (end < line.size() && isdigit((unsigned char)line[end])) value = value * 10 + (line[end++] - '0');
            numbers.push_back(negative ? -value : value);
            i = end;
        } else {
            i++;
        }
    }
    return numbers;
}

void rotate_right(deque<int>& circle, int times) {
    for (int i = 0; i < times; i++) {
        circle.push_front(circle.back());
        circle.pop_back();
    }
}

void rotate_left(deque<int>& circle, int times) {
    for (int i = 0; i < times; i++) {
        circle.push_back(circle.front());
        circle.pop_front();
    }
}

ll high_score(int num_players, int last_marble) {
    // The current marble is always at the right end of the deque
    deque<int> circle = {0};
    vector<ll> scores(num_players, 0);
    for (int marble = 1; marble <= last_marble; marble++) {
        if (marble % 23 == 0) {
            rotate_right(circle, 7);
            scores[marble % num_players] += marble + circle.back();
            circle.pop_back();
            rotate_left(circle, 1);
        } else {
            rotate_left(circle, 1);
            circle.push_back(marble);
        }
    }
    return *max_element(scores.begin(), scores.end());
}

int main(int argc, char** argv) {
    // e.g. "10 players; last marble is worth 1618 points"
    vector<ll> numbers = numbers_in(read_text(argv[1]));
    int num_players = numbers[0], last_marble = numbers[1];

    cout << "Part 1 res: " << high_score(num_players, last_marble) << endl;
    cout << "Part 2 res: " << high_score(num_players, last_marble * 100) << endl;
}
