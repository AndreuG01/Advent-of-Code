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

bool has_abba(const string& s) {
    for (size_t i = 0; i + 3 < s.size(); i++) {
        if (s[i] == s[i + 3] && s[i + 1] == s[i + 2] && s[i] != s[i + 1]) return true;
    }
    return false;
}

bool supports_tls(const vector<string>& supernets, const vector<string>& hypernets) {
    bool found = false;
    for (const string& part : supernets) found = found || has_abba(part);
    for (const string& part : hypernets) {
        if (has_abba(part)) return false;
    }
    return found;
}

bool supports_ssl(const vector<string>& supernets, const vector<string>& hypernets) {
    for (const string& part : supernets) {
        for (size_t i = 0; i + 2 < part.size(); i++) {
            char a = part[i], b = part[i + 1], c = part[i + 2];
            if (a != c || a == b) continue;
            string bab = {b, a, b};
            for (const string& hypernet : hypernets) {
                if (hypernet.find(bab) != string::npos) return true;
            }
        }
    }
    return false;
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    int part_1_res = 0;
    int part_2_res = 0;

    for (string line : file_content) {
        // Splitting on the brackets leaves the hypernet sequences at the odd positions
        replace(line.begin(), line.end(), '[', ']');
        vector<string> parts = split(line, ']');
        vector<string> supernets, hypernets;
        for (size_t i = 0; i < parts.size(); i++) {
            (i % 2 == 0 ? supernets : hypernets).push_back(parts[i]);
        }
        part_1_res += supports_tls(supernets, hypernets);
        part_2_res += supports_ssl(supernets, hypernets);
    }

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
