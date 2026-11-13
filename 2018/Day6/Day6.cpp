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

int main(int argc, char** argv) {
    vector<pair<int, int>> coordinates;
    for (const string& line : read_lines(argv[1])) {
        vector<ll> numbers = numbers_in(line);
        coordinates.push_back({numbers[0], numbers[1]});
    }

    // The example uses a smaller limit than the real input
    int max_total = string(argv[1]).find("example") != string::npos ? 32 : 10000;

    int min_x = INT32_MAX, max_x = INT32_MIN, min_y = INT32_MAX, max_y = INT32_MIN;
    for (auto [x, y] : coordinates) {
        min_x = min(min_x, x);
        max_x = max(max_x, x);
        min_y = min(min_y, y);
        max_y = max(max_y, y);
    }

    int part_2_res = 0;
    vector<int> areas(coordinates.size(), 0);
    set<int> infinite;
    for (int x = min_x; x <= max_x; x++) {
        for (int y = min_y; y <= max_y; y++) {
            vector<int> distances;
            for (auto [cx, cy] : coordinates) distances.push_back(abs(x - cx) + abs(y - cy));
            int closest = *min_element(distances.begin(), distances.end());

            if (accumulate(distances.begin(), distances.end(), 0) < max_total) part_2_res++;

            if (count(distances.begin(), distances.end(), closest) == 1) {
                int owner = find(distances.begin(), distances.end(), closest) - distances.begin();
                areas[owner]++;
                // An area that reaches the border keeps growing outside of it
                if (x == min_x || x == max_x || y == min_y || y == max_y) infinite.insert(owner);
            }
        }
    }

    int part_1_res = 0;
    for (size_t i = 0; i < areas.size(); i++) {
        if (!infinite.count(i)) part_1_res = max(part_1_res, areas[i]);
    }

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
