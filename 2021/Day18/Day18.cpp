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

// A number is stored as its regular numbers in order, each as {value, depth}
typedef vector<array<int, 2>> Number;

Number parse_number(const string& line) {
    Number number;
    int depth = 0;
    for (char c : line) {
        if (c == '[') depth += 1;
        else if (c == ']') depth -= 1;
        else if (c != ',') number.push_back({c - '0', depth});
    }
    return number;
}

bool explode(Number& number) {
    for (size_t i = 0; i + 1 < number.size(); i++) {
        if (number[i][1] > 4) {
            int left = number[i][0];
            int right = number[i + 1][0];
            if (i > 0) number[i - 1][0] += left;
            if (i + 2 < number.size()) number[i + 2][0] += right;
            number.erase(number.begin() + i + 1);
            number[i] = {0, 4};
            return true;
        }
    }
    return false;
}

bool split_number(Number& number) {
    for (size_t i = 0; i < number.size(); i++) {
        int value = number[i][0], depth = number[i][1];
        if (value >= 10) {
            number[i] = {value / 2, depth + 1};
            number.insert(number.begin() + i + 1, {value - value / 2, depth + 1});
            return true;
        }
    }
    return false;
}

Number add(const Number& first, const Number& second) {
    Number number;
    for (const auto& element : first) number.push_back({element[0], element[1] + 1});
    for (const auto& element : second) number.push_back({element[0], element[1] + 1});
    // Explodes always go first, splits only when there is nothing to explode
    while (explode(number) || split_number(number)) {
    }
    return number;
}

int magnitude(Number number) {
    while (number.size() > 1) {
        // The deepest numbers always come in pairs
        int deepest = 0;
        for (const auto& element : number) deepest = max(deepest, element[1]);
        for (size_t i = 0; i + 1 < number.size(); i++) {
            if (number[i][1] == deepest && number[i + 1][1] == deepest) {
                int value = 3 * number[i][0] + 2 * number[i + 1][0];
                number.erase(number.begin() + i + 1);
                number[i] = {value, deepest - 1};
                break;
            }
        }
    }
    return number[0][0];
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    vector<Number> numbers;
    for (const string& line : file_content) numbers.push_back(parse_number(line));

    Number total = numbers[0];
    for (size_t i = 1; i < numbers.size(); i++) total = add(total, numbers[i]);
    int part_1_res = magnitude(total);

    int part_2_res = 0;
    for (size_t i = 0; i < numbers.size(); i++) {
        for (size_t j = 0; j < numbers.size(); j++) {
            if (i != j) part_2_res = max(part_2_res, magnitude(add(numbers[i], numbers[j])));
        }
    }

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
