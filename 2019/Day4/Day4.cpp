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

vector<int> group_sizes(const string& password) {
    // The digits never decrease, so equal digits are always next to each other
    vector<int> sizes = {1};
    for (size_t i = 1; i < password.size(); i++) {
        if (password[i] == password[i - 1]) sizes.back()++;
        else sizes.push_back(1);
    }
    return sizes;
}

bool never_decreases(const string& password) {
    for (size_t i = 1; i < password.size(); i++) {
        if (password[i] < password[i - 1]) return false;
    }
    return true;
}

int main(int argc, char** argv) {
    vector<string> range = split(read_text(argv[1]), '-');
    int low = stoi(range[0]), high = stoi(range[1]);

    int part_1_res = 0;
    int part_2_res = 0;
    for (int number = low; number <= high; number++) {
        string password = to_string(number);
        if (!never_decreases(password)) continue;
        vector<int> sizes = group_sizes(password);
        if (*max_element(sizes.begin(), sizes.end()) >= 2) part_1_res++;
        if (find(sizes.begin(), sizes.end(), 2) != sizes.end()) part_2_res++;
    }

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
