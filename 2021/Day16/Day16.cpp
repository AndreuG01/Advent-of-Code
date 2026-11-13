#include <algorithm>
#include <array>
#include <cctype>
#include <cstdlib>
#include <cstdint>
#include <cstring>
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
#include <unordered_map>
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

vector<ll> find_numbers(const string& s) {
    // Every integer in the text, with its sign
    vector<ll> numbers;
    size_t i = 0;
    while (i < s.size()) {
        bool negative = s[i] == '-' && i + 1 < s.size() && isdigit((unsigned char)s[i + 1]);
        if (negative || isdigit((unsigned char)s[i])) {
            size_t used;
            numbers.push_back(stoll(s.substr(i), &used));
            i += used;
        } else {
            i += 1;
        }
    }
    return numbers;
}

const int GROUP_LENGTH = 5;

string bits;
size_t position = 0;
ll version_sum = 0;

ll read_bits(int amount) {
    ll value = 0;
    for (int i = 0; i < amount; i++) {
        value = value * 2 + (bits[position] - '0');
        position += 1;
    }
    return value;
}

ll read_literal() {
    ll value = 0;
    bool last_group = false;
    while (!last_group) {
        last_group = read_bits(1) == 0;
        value = value * 16 + read_bits(GROUP_LENGTH - 1);
    }
    return value;
}

ll apply_operation(int id, const vector<ll>& values) {
    switch (id) {
        case 0: return accumulate(values.begin(), values.end(), 0LL);
        case 1: return accumulate(values.begin(), values.end(), 1LL, multiplies<ll>());
        case 2: return *min_element(values.begin(), values.end());
        case 3: return *max_element(values.begin(), values.end());
        case 5: return values[0] > values[1];
        case 6: return values[0] < values[1];
        default: return values[0] == values[1];
    }
}

// Reads the packet at position, adding its version to version_sum, and returns its value
ll read_packet() {
    version_sum += read_bits(3);
    int id = read_bits(3);
    if (id == 4) return read_literal();

    vector<ll> values;
    if (read_bits(1) == 0) {
        ll length_subpackets = read_bits(15);
        size_t end = position + length_subpackets;
        while (position < end) values.push_back(read_packet());
    } else {
        ll number_subpackets = read_bits(11);
        for (ll i = 0; i < number_subpackets; i++) values.push_back(read_packet());
    }
    return apply_operation(id, values);
}

int main(int argc, char** argv) {
    string file_content = read_text(argv[1]);

    for (char c : file_content) {
        int value = stoi(string(1, c), nullptr, 16);
        for (int bit = 3; bit >= 0; bit--) bits += (value >> bit) & 1 ? '1' : '0';
    }

    ll part_2_res = read_packet();
    ll part_1_res = version_sum;

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
