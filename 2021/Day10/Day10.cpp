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

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    map<char, char> closing_characters = {{'[', ']'}, {'(', ')'}, {'<', '>'}, {'{', '}'}};
    map<char, int> corrupted_score = {{')', 3}, {']', 57}, {'}', 1197}, {'>', 25137}};
    map<char, int> closing_score = {{')', 1}, {']', 2}, {'}', 3}, {'>', 4}};

    int part_1_res = 0;
    vector<ll> score_list;

    for (const string& line : file_content) {
        vector<char> stack;
        bool corrupted = false;
        for (char c : line) {
            if (closing_characters.count(c)) {
                // If the character is not a closing character, push it to the stack
                stack.push_back(c);
            } else {
                char top_character = stack.back();
                stack.pop_back();
                if (closing_characters[top_character] != c) {
                    // The top character does not close the chunk
                    part_1_res += corrupted_score[c];
                    corrupted = true;
                    break;
                }
            }
        }

        if (!corrupted) {
            ll total_score = 0;
            for (int i = stack.size() - 1; i >= 0; i--) {
                total_score = total_score * 5 + closing_score[closing_characters[stack[i]]];
            }
            score_list.push_back(total_score);
        }
    }

    sort(score_list.begin(), score_list.end());
    ll part_2_res = score_list[score_list.size() / 2];

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
