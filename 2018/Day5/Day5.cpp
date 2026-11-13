#include <algorithm>
#include <array>
#include <cctype>
#include <cstdint>
#include <deque>
#include <fstream>
#include <functional>
#include <iostream>
#include <map>
#include <numeric>
#include <queue>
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

// Every integer in a line, with its sign when it has one
vector<ll> numbers_in(const string& line) {
    vector<ll> numbers;
    size_t i = 0;
    while (i < line.size()) {
        bool negative = line[i] == '-' && i + 1 < line.size() && isdigit((unsigned char)line[i + 1]);
        if (isdigit((unsigned char)line[i]) || negative) {
            size_t end = i + (negative ? 1 : 0);
            ll value = 0;
            while (end < line.size() && isdigit((unsigned char)line[end])) value = value * 10 + (line[end++] - '0');
            numbers.push_back(negative ? -value : value);
            i = end;
        } else {
            i++;
        }
    }
    return numbers;
}

int react(const string& polymer) {
    // Same letter, opposite case: their codes differ by exactly 32
    string stack;
    for (char unit : polymer) {
        if (!stack.empty() && abs(stack.back() - unit) == 32) {
            stack.pop_back();
        } else {
            stack.push_back(unit);
        }
    }
    return stack.size();
}

int main(int argc, char** argv) {
    string file_content = read_text(argv[1]);

    int part_1_res = react(file_content);

    int part_2_res = file_content.size();
    for (char letter = 'a'; letter <= 'z'; letter++) {
        string without;
        for (char unit : file_content) {
            if (tolower(unit) != letter) without += unit;
        }
        part_2_res = min(part_2_res, react(without));
    }

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
