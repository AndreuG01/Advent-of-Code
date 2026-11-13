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
    vector<vector<ll>> points;
    for (const string& line : read_lines(argv[1])) points.push_back(numbers_in(line));

    auto distance = [](const vector<ll>& a, const vector<ll>& b) {
        ll total = 0;
        for (size_t i = 0; i < a.size(); i++) total += abs(a[i] - b[i]);
        return total;
    };

    // Flood fill: every point reached from a new one is in its constellation
    int part_1_res = 0;
    vector<bool> visited(points.size(), false);
    for (size_t start = 0; start < points.size(); start++) {
        if (visited[start]) continue;
        part_1_res++;
        visited[start] = true;
        vector<size_t> pending = {start};
        while (!pending.empty()) {
            size_t curr = pending.back();
            pending.pop_back();
            for (size_t other = 0; other < points.size(); other++) {
                if (!visited[other] && distance(points[curr], points[other]) <= 3) {
                    visited[other] = true;
                    pending.push_back(other);
                }
            }
        }
    }

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: 0" << endl;
}
