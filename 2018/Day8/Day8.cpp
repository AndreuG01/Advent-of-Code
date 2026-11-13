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

vector<ll> numbers;

// Returns (position after the node, sum of its metadata, value of the node)
tuple<size_t, ll, ll> read_node(size_t pos) {
    ll num_children = numbers[pos], num_metadata = numbers[pos + 1];
    pos += 2;

    ll metadata_sum = 0;
    vector<ll> child_values;
    for (ll i = 0; i < num_children; i++) {
        auto [next, child_sum, child_value] = read_node(pos);
        pos = next;
        metadata_sum += child_sum;
        child_values.push_back(child_value);
    }

    ll value = 0;
    for (ll i = 0; i < num_metadata; i++) {
        ll m = numbers[pos + i];
        metadata_sum += m;
        if (num_children == 0) {
            value += m;
        } else if (1 <= m && m <= num_children) {
            // Metadata entries are 1-based indexes; the ones out of range count as 0
            value += child_values[m - 1];
        }
    }

    return {pos + num_metadata, metadata_sum, value};
}

int main(int argc, char** argv) {
    numbers = numbers_in(read_text(argv[1]));

    auto [_, part_1_res, part_2_res] = read_node(0);

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
