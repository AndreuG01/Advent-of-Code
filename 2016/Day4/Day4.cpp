#include <algorithm>
#include <array>
#include <cstdint>
#include <cmath>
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

string checksum(const string& name) {
    map<char, int> counts;
    for (char letter : name) {
        if (letter != '-') counts[letter]++;
    }
    vector<char> letters;
    for (const auto& [letter, count] : counts) letters.push_back(letter);
    // Most common letters first, ties in alphabetical order
    stable_sort(letters.begin(), letters.end(), [&](char a, char b) { return counts[a] > counts[b]; });
    return string(letters.begin(), letters.begin() + min<size_t>(5, letters.size()));
}

string decrypt(const string& name, int sector) {
    string res;
    for (char c : name) {
        if (c == '-') res += ' ';
        else res += (char)((c - 'a' + sector) % 26 + 'a');
    }
    return res;
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    int part_1_res = 0;
    int part_2_res = 0;

    for (const string& line : file_content) {
        // e.g. "aaaaa-bbb-z-y-x-123[abxyz]"
        size_t dash = line.rfind('-');
        size_t bracket = line.find('[');
        string name = line.substr(0, dash);
        int sector = stoi(line.substr(dash + 1, bracket - dash - 1));
        string expected = line.substr(bracket + 1, line.size() - bracket - 2);

        if (checksum(name) == expected) {
            part_1_res += sector;
            if (decrypt(name, sector).find("northpole") != string::npos) part_2_res = sector;
        }
    }

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
