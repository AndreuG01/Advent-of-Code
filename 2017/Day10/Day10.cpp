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

void knot_round(vector<int>& marks, const vector<int>& lengths, int& position, int& skip) {
    int size = marks.size();
    for (int length : lengths) {
        for (int i = 0; i < length / 2; i++) {
            swap(marks[(position + i) % size], marks[(position + length - 1 - i) % size]);
        }
        position = (position + length + skip) % size;
        skip++;
    }
}

string knot_hash(const string& text) {
    vector<int> lengths;
    for (unsigned char c : text) lengths.push_back(c);
    for (int length : {17, 31, 73, 47, 23}) lengths.push_back(length);

    vector<int> marks(256);
    iota(marks.begin(), marks.end(), 0);
    int position = 0, skip = 0;
    for (int i = 0; i < 64; i++) knot_round(marks, lengths, position, skip);

    string hash_text;
    char digits[3];
    for (int block = 0; block < 256; block += 16) {
        int dense = 0;
        for (int i = 0; i < 16; i++) dense ^= marks[block + i];
        snprintf(digits, sizeof(digits), "%02x", dense);
        hash_text += digits;
    }
    return hash_text;
}

int main(int argc, char** argv) {
    string file_content = read_text(argv[1]);

    // The example uses a list of 5 marks instead of 256
    int size = strstr(argv[1], "example") ? 5 : 256;

    vector<int> marks(size);
    iota(marks.begin(), marks.end(), 0);
    vector<int> lengths;
    for (const string& value : split(file_content, ',')) lengths.push_back(stoi(value));
    int position = 0, skip = 0;
    knot_round(marks, lengths, position, skip);

    int part_1_res = marks[0] * marks[1];
    string part_2_res = knot_hash(file_content);

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
