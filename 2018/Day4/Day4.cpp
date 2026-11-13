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
    vector<string> lines = read_lines(argv[1]);
    // The timestamps sort as plain text, so sorting the lines puts them in order
    sort(lines.begin(), lines.end());

    // asleep[guard][minute] = how many days the guard slept during that minute
    map<int, array<int, 60>> asleep;
    int guard = 0;
    int fell_asleep = 0;
    for (const string& line : lines) {
        int minute = stoi(line.substr(15, 2));
        if (line.find("Guard") != string::npos) {
            size_t hash = line.find('#');
            guard = stoi(line.substr(hash + 1));
            if (!asleep.count(guard)) asleep[guard] = {};
        } else if (line.find("falls asleep") != string::npos) {
            fell_asleep = minute;
        } else {
            for (int m = fell_asleep; m < minute; m++) asleep[guard][m]++;
        }
    }

    // Strategy 1: the guard who sleeps the most, and their favourite minute
    // Strategy 2: the guard who sleeps the most on the same minute
    int sleepiest = 0, most_total = -1, steadiest = 0, most_minute = -1;
    for (auto& [id, minutes] : asleep) {
        int total = accumulate(minutes.begin(), minutes.end(), 0);
        int best = *max_element(minutes.begin(), minutes.end());
        if (total > most_total) {
            most_total = total;
            sleepiest = id;
        }
        if (best > most_minute) {
            most_minute = best;
            steadiest = id;
        }
    }

    auto favourite = [&](int id) {
        return (int)(max_element(asleep[id].begin(), asleep[id].end()) - asleep[id].begin());
    };

    cout << "Part 1 res: " << sleepiest * favourite(sleepiest) << endl;
    cout << "Part 2 res: " << steadiest * favourite(steadiest) << endl;
}
