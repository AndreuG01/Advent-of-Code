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

string dragon(string data, size_t length) {
    while (data.size() < length) {
        string flipped(data.rbegin(), data.rend());
        for (char& c : flipped) c = c == '0' ? '1' : '0';
        data = data + "0" + flipped;
    }
    return data.substr(0, length);
}

string checksum(const string& data) {
    // Each round halves the length until it's odd, so a checksum character comes
    // from a chunk of size 2^rounds: it's 1 when the chunk has an even number of 1s
    size_t chunk = 1;
    while ((data.size() / chunk) % 2 == 0) chunk *= 2;

    string res;
    for (size_t start = 0; start < data.size(); start += chunk) {
        int ones = count(data.begin() + start, data.begin() + start + chunk, '1');
        res += ones % 2 == 0 ? '1' : '0';
    }
    return res;
}

int main(int argc, char** argv) {
    string file_content = read_text(argv[1]);

    // The example fills a smaller disk
    bool is_example = string(argv[1]).find("example") != string::npos;

    cout << "Part 1 res: " << checksum(dragon(file_content, is_example ? 20 : 272)) << '\n';
    cout << "Part 2 res: " << checksum(dragon(file_content, 35651584)) << '\n';
}
