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

const int SIZE = 300;
int serial_number;
int sums[SIZE + 1][SIZE + 1];

int power_level(int x, int y) {
    int rack_id = x + 10;
    int power = (rack_id * y + serial_number) * rack_id;
    return (power / 100) % 10 - 5;
}

tuple<int, int, int> best_square(int size) {
    tuple<int, int, int> best = {-1000000000, 0, 0};
    for (int y = 1; y <= SIZE - size + 1; y++) {
        for (int x = 1; x <= SIZE - size + 1; x++) {
            int total = sums[y + size - 1][x + size - 1] - sums[y - 1][x + size - 1] - sums[y + size - 1][x - 1] + sums[y - 1][x - 1];
            if (total > get<0>(best)) best = {total, x, y};
        }
    }
    return best;
}

int main(int argc, char** argv) {
    serial_number = stoi(read_text(argv[1]));

    // sums[y][x] = total power of the rectangle from (1, 1) to (x, y), so that the
    // total of any square takes four lookups
    for (int y = 1; y <= SIZE; y++) {
        for (int x = 1; x <= SIZE; x++) {
            sums[y][x] = power_level(x, y) + sums[y - 1][x] + sums[y][x - 1] - sums[y - 1][x - 1];
        }
    }

    auto [_, first_x, first_y] = best_square(3);

    string part_2_res;
    int best_total = -1000000000;
    for (int size = 1; size <= SIZE; size++) {
        auto [total, x, y] = best_square(size);
        if (total > best_total) {
            best_total = total;
            part_2_res = to_string(x) + "," + to_string(y) + "," + to_string(size);
        }
    }

    cout << "Part 1 res: " << first_x << "," << first_y << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
