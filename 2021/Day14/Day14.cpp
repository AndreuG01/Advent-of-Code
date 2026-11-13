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

string polymer_template;

ll score(const map<string, ll>& pair_occurrences) {
    // Every letter is the first of a pair, except the last letter of the polymer, which never changes
    map<char, ll> letter_occurrences;
    letter_occurrences[polymer_template.back()] = 1;
    for (const auto& [pair, count] : pair_occurrences) letter_occurrences[pair[0]] += count;

    ll biggest = 0, smallest = INT64_MAX;
    for (const auto& [letter, count] : letter_occurrences) {
        biggest = max(biggest, count);
        smallest = min(smallest, count);
    }
    return biggest - smallest;
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    polymer_template = file_content[0];
    map<string, string> intersection_rules;
    for (size_t i = 2; i < file_content.size(); i++) {
        size_t arrow = file_content[i].find(" -> ");
        intersection_rules[file_content[i].substr(0, arrow)] = file_content[i].substr(arrow + 4);
    }

    // The polymer doubles each step, so only count how many times each pair appears
    map<string, ll> pair_occurrences;
    for (size_t j = 0; j + 1 < polymer_template.size(); j++) pair_occurrences[polymer_template.substr(j, 2)] += 1;

    ll part_1_res = 0;
    for (int i = 0; i < 40; i++) {
        map<string, ll> new_occurrences;
        for (const auto& [pair, count] : pair_occurrences) {
            string inserted = intersection_rules[pair];
            new_occurrences[pair[0] + inserted] += count;
            new_occurrences[inserted + pair[1]] += count;
        }
        pair_occurrences = new_occurrences;
        if (i == 9) part_1_res = score(pair_occurrences);
    }

    ll part_2_res = score(pair_occurrences);

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
