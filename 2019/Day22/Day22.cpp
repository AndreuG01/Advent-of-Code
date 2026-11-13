#include <algorithm>
#include <array>
#include <cstdint>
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

typedef __int128 big;

vector<string> file_content;

pair<big, big> shuffle(big size) {
    // A shuffle moves the card at position p to (a * p + b) % size
    big a = 1, b = 0;
    for (const string& line : file_content) {
        if (line == "deal into new stack") {
            a = -a;
            b = -b - 1;
        } else {
            big value = stoll(split(line).back());
            if (line.rfind("cut", 0) == 0) {
                b -= value;
            } else {
                a *= value;
                b *= value;
            }
        }
        a = (a % size + size) % size;
        b = (b % size + size) % size;
    }
    return {a, b};
}

pair<big, big> repeat(big a, big b, ll times, big size) {
    // Same as modular exponentiation: applying the shuffle to itself doubles it
    big result_a = 1, result_b = 0;
    while (times > 0) {
        if (times % 2 == 1) {
            result_a = result_a * a % size;
            result_b = (result_b * a + b) % size;
        }
        b = (a * b + b) % size;
        a = a * a % size;
        times /= 2;
    }
    return {result_a, result_b};
}

big power(big base, big exponent, big size) {
    big result = 1;
    while (exponent > 0) {
        if (exponent % 2 == 1) result = result * base % size;
        base = base * base % size;
        exponent /= 2;
    }
    return result;
}

int main(int argc, char** argv) {
    file_content = read_lines(argv[1]);

    big size = 10007;
    auto [a, b] = shuffle(size);
    ll part_1_res = (a * 2019 + b) % size;

    // Which card ends at position 2020: undo a * p + b. The size is prime
    size = 119315717514047;
    auto [one_a, one_b] = shuffle(size);
    auto [all_a, all_b] = repeat(one_a, one_b, 101741582076661, size);
    ll part_2_res = ((2020 - all_b + size) % size) * power(all_a, size - 2, size) % size;

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
