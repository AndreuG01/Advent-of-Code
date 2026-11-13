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

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    vector<ll> left_nums, right_nums;
    for (const string& line : file_content) {
        stringstream parsed_line(line);
        ll num_left, num_right;
        parsed_line >> num_left >> num_right;
        left_nums.push_back(num_left);
        right_nums.push_back(num_right);
    }
    sort(left_nums.begin(), left_nums.end());
    sort(right_nums.begin(), right_nums.end());

    map<ll, ll> right_counter;
    for (ll num : right_nums) right_counter[num]++;

    ll part_1_res = 0;
    ll part_2_res = 0;
    for (size_t i = 0; i < left_nums.size(); i++) {
        part_1_res += llabs(right_nums[i] - left_nums[i]);
        part_2_res += left_nums[i] * right_counter[left_nums[i]];
    }

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
