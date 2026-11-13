#include <algorithm>
#include <array>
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

const ll PRUNE = 16777216;

ll next_secret(ll secret) {
    secret = (secret ^ (secret * 64)) % PRUNE;
    secret = (secret ^ (secret / 32)) % PRUNE;
    secret = (secret ^ (secret * 2048)) % PRUNE;
    return secret;
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    // The price is the last digit of each secret. For every buyer note the
    // price the first time each sequence of four changes appears (that is when
    // the monkey would sell), and add it to that sequence's total. Each change
    // is between -9 and 9, so a sequence fits in a number in base 19.
    const int sequences = 19 * 19 * 19 * 19;
    vector<int> bananas(sequences, 0);
    vector<int> seen(sequences, -1);

    ll part_1_res = 0;
    for (size_t buyer = 0; buyer < file_content.size(); buyer++) {
        ll secret = stoll(file_content[buyer]);
        int sequence = 0;
        for (int i = 1; i <= 2000; i++) {
            ll next = next_secret(secret);
            int change = next % 10 - secret % 10;
            sequence = (sequence * 19 + change + 9) % sequences;
            secret = next;
            if (i >= 4 && seen[sequence] != (int)buyer) {
                seen[sequence] = buyer;
                bananas[sequence] += secret % 10;
            }
        }
        part_1_res += secret;
    }

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << *max_element(bananas.begin(), bananas.end()) << '\n';
}
