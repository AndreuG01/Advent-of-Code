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

vector<int> count_zero_freq(const vector<string>& numbers) {
    vector<int> zeros(numbers[0].size(), 0);
    for (const string& number : numbers) {
        for (size_t i = 0; i < number.size(); i++) {
            if (number[i] == '0') zeros[i] += 1;
        }
    }
    return zeros;
}

int find_rating(vector<string> numbers, bool most_common) {
    size_t idx_to_compare = 0;
    while (numbers.size() != 1) {
        // Every time that we remove elements, we have to recalculate the frequencies
        bool zeros_win = count_zero_freq(numbers)[idx_to_compare] > (int)numbers.size() / 2;
        char keep = zeros_win == most_common ? '0' : '1';
        vector<string> remaining;
        for (const string& number : numbers) {
            if (number[idx_to_compare] == keep) remaining.push_back(number);
        }
        numbers = remaining;
        idx_to_compare += 1;
    }
    return stoi(numbers[0], nullptr, 2);
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    string gamma_rate, epsilon_rate;
    for (int zeros : count_zero_freq(file_content)) {
        if (zeros > (int)file_content.size() / 2) {
            gamma_rate += "0";
            epsilon_rate += "1";
        } else {
            gamma_rate += "1";
            epsilon_rate += "0";
        }
    }

    int part_1_res = stoi(gamma_rate, nullptr, 2) * stoi(epsilon_rate, nullptr, 2);
    int part_2_res = find_rating(file_content, true) * find_rating(file_content, false);

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
