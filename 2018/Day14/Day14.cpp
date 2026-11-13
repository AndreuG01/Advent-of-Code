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

int main(int argc, char** argv) {
    string file_content = read_text(argv[1]);
    size_t num_recipes = stoi(file_content);
    vector<int> target;
    for (char digit : file_content) target.push_back(digit - '0');

    vector<int> scores = {3, 7};
    size_t elf_1 = 0, elf_2 = 1;
    size_t matched = 0;  // scores checked so far against the target
    size_t part_2_res = 0;

    while (!part_2_res || scores.size() < num_recipes + 10) {
        int total = scores[elf_1] + scores[elf_2];
        if (total >= 10) scores.push_back(total / 10);
        scores.push_back(total % 10);
        elf_1 = (elf_1 + 1 + scores[elf_1]) % scores.size();
        elf_2 = (elf_2 + 1 + scores[elf_2]) % scores.size();

        // A round can add two scores, so look at every new position
        while (!part_2_res && matched + target.size() <= scores.size()) {
            if (equal(target.begin(), target.end(), scores.begin() + matched)) part_2_res = matched;
            matched++;
        }
    }

    string part_1_res;
    for (size_t i = num_recipes; i < num_recipes + 10; i++) part_1_res += to_string(scores[i]);

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
