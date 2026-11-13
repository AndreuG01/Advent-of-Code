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

vector<int> phase(const vector<int>& signal) {
    // The pattern of output i is blocks of i + 1 values: 0, 1, 0, -1.
    // With running sums, each block is a single subtraction
    size_t size = signal.size();
    vector<int> sums(size + 1, 0);
    for (size_t i = 0; i < size; i++) sums[i + 1] = sums[i] + signal[i];
    vector<int> result;
    for (size_t i = 0; i < size; i++) {
        size_t block = i + 1;
        int total = 0;
        int sign = 1;
        for (size_t start = i; start < size; start += 2 * block) {
            total += sign * (sums[min(start + block, size)] - sums[start]);
            sign = -sign;
        }
        result.push_back(abs(total) % 10);
    }
    return result;
}

int main(int argc, char** argv) {
    string file_content = read_text(argv[1]);
    vector<int> digits;
    for (char c : file_content) digits.push_back(c - '0');

    vector<int> signal = digits;
    for (int i = 0; i < 100; i++) signal = phase(signal);
    string part_1_res;
    for (int i = 0; i < 8; i++) part_1_res += to_string(signal[i]);

    // The message is in the second half of the signal. There the pattern is only
    // zeros and then ones, so each digit is the sum of itself and all the next ones
    size_t offset = stoi(file_content.substr(0, 7));
    size_t total_size = digits.size() * 10000;
    string part_2_res = "0";
    if (total_size / 2 <= offset && offset < total_size) {
        vector<int> tail;
        for (size_t i = total_size; i > offset; i--) tail.push_back(digits[(i - 1) % digits.size()]);
        for (int i = 0; i < 100; i++) {
            int sum = 0;
            for (int& value : tail) {
                sum = (sum + value) % 10;
                value = sum;
            }
        }
        part_2_res = "";
        for (int i = 1; i <= 8; i++) part_2_res += to_string(tail[tail.size() - i]);
    }

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
