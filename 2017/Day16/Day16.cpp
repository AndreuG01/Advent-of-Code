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

vector<string> moves;

string dance(string programs) {
    for (const string& move : moves) {
        if (move[0] == 's') {
            int spin = stoi(move.substr(1));
            rotate(programs.begin(), programs.end() - spin, programs.end());
        } else if (move[0] == 'x') {
            vector<string> positions = split(move.substr(1), '/');
            swap(programs[stoi(positions[0])], programs[stoi(positions[1])]);
        } else {
            swap(programs[programs.find(move[1])], programs[programs.find(move[3])]);
        }
    }
    return programs;
}

int main(int argc, char** argv) {
    moves = split(read_text(argv[1]), ',');

    // The example dances with five programs instead of sixteen
    int size = strstr(argv[1], "example") ? 5 : 16;
    string start;
    for (int i = 0; i < size; i++) start += 'a' + i;

    string part_1_res = dance(start);

    // The dance repeats after a few rounds, so a billion dances need only the remainder
    vector<string> orders;
    string programs = start;
    while (find(orders.begin(), orders.end(), programs) == orders.end()) {
        orders.push_back(programs);
        programs = dance(programs);
    }
    string part_2_res = orders[1000000000 % orders.size()];

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
