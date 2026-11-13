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

int summatory(int number) {
    return number * (number + 1) / 2;
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    vector<int> numbers;
    for (const string& number : split(file_content[0], ',')) numbers.push_back(stoi(number));
    sort(numbers.begin(), numbers.end());

    // If we sort the numbers, the position closer to all the others is the middle one
    int mid_position = numbers[numbers.size() / 2];
    int part_1_res = 0;
    for (int number : numbers) part_1_res += abs(number - mid_position);

    int part_2_res = INT32_MAX;
    for (int i = 0; i < (int)numbers.size(); i++) {
        int cost = 0;
        for (int number : numbers) cost += summatory(abs(i - number));
        part_2_res = min(part_2_res, cost);
    }

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
