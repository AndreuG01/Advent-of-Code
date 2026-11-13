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

int fuel_for(int mass) {
    return mass / 3 - 2;
}

int total_fuel(int mass) {
    // The fuel also has mass, so keep adding fuel until it needs none
    int total = 0;
    int fuel = fuel_for(mass);
    while (fuel > 0) {
        total += fuel;
        fuel = fuel_for(fuel);
    }
    return total;
}

int main(int argc, char** argv) {
    ll part_1_res = 0;
    ll part_2_res = 0;
    for (const string& line : read_lines(argv[1])) {
        part_1_res += fuel_for(stoi(line));
        part_2_res += total_fuel(stoi(line));
    }

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
