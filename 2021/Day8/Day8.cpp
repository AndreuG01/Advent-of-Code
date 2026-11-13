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

int matches(const string& s, const string& other) {
    int total = 0;
    for (char c : other) {
        if (s.find(c) != string::npos) total += 1;
    }
    return total;
}

// The first signal with this many matches, removed from the list
string take_signal(vector<string>& signals, const string& other, function<bool(int)> check) {
    for (size_t i = 0; i < signals.size(); i++) {
        if (check(matches(signals[i], other))) {
            string signal = signals[i];
            signals.erase(signals.begin() + i);
            return signal;
        }
    }
    return "";
}

string sort_string(string s) {
    sort(s.begin(), s.end());
    return s;
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    int part_1_res = 0;
    int part_2_res = 0;

    for (const string& line : file_content) {
        size_t bar = line.find(" | ");
        vector<string> signals = split(line.substr(0, bar));
        vector<string> output = split(line.substr(bar + 3));

        for (const string& digit : output) {
            if (digit.size() == 2 || digit.size() == 3 || digit.size() == 4 || digit.size() == 7) part_1_res += 1;
        }

        string numbers[10];
        vector<string> five_length_list, six_length_list;
        for (const string& signal : signals) {
            if (signal.size() == 2) numbers[1] = signal;
            else if (signal.size() == 4) numbers[4] = signal;
            else if (signal.size() == 3) numbers[7] = signal;
            else if (signal.size() == 7) numbers[8] = signal;
            else if (signal.size() == 5) five_length_list.push_back(signal);
            else six_length_list.push_back(signal);
        }

        // Given a 1 and 2, 3, 5, only the 3 has both segments of the 1
        numbers[3] = take_signal(five_length_list, numbers[1], [](int total) { return total == 2; });
        // Given a 4 and 2, 5, the 5 has 3 of its segments
        numbers[5] = take_signal(five_length_list, numbers[4], [](int total) { return total == 3; });
        // The remaining number is the 2
        numbers[2] = five_length_list[0];
        // Given a 7 and 0, 6, 9, only the 6 doesn't have its 3 segments
        numbers[6] = take_signal(six_length_list, numbers[7], [](int total) { return total != 3; });
        // Given a 4 and 0, 9, the 9 has its 4 segments
        numbers[9] = take_signal(six_length_list, numbers[4], [](int total) { return total == 4; });
        // The remaining number is the 0
        numbers[0] = six_length_list[0];

        map<string, int> sorted_numbers;
        for (int i = 0; i < 10; i++) sorted_numbers[sort_string(numbers[i])] = i;

        int value = 0;
        for (const string& digit : output) value = value * 10 + sorted_numbers[sort_string(digit)];
        part_2_res += value;
    }

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
