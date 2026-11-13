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

bool is_valid_1(const vector<int>& nums) {
    // Valid if all increasing or decreasing, that is, all differences are positive or negative
    bool all_positive = true, all_negative = true, all_small = true;
    for (size_t i = 1; i < nums.size(); i++) {
        int diff = nums[i] - nums[i - 1];
        if (diff <= 0) all_positive = false;
        if (diff >= 0) all_negative = false;
        if (abs(diff) < 1 || abs(diff) > 3) all_small = false;
    }
    return (all_positive || all_negative) && all_small;
}

bool is_valid_2(const vector<int>& nums) {
    for (size_t i = 0; i < nums.size(); i++) {
        vector<int> tmp;
        for (size_t j = 0; j < nums.size(); j++) {
            if (i != j) tmp.push_back(nums[j]);
        }
        if (is_valid_1(tmp)) return true;
    }
    return false;
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    int part_1_res = 0;
    int part_2_res = 0;
    for (const string& line : file_content) {
        vector<int> line_nums;
        for (const string& num : split(line)) line_nums.push_back(stoi(num));
        if (is_valid_1(line_nums)) part_1_res++;
        if (is_valid_2(line_nums)) part_2_res++;
    }

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
