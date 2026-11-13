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

set<string> rules;

set<ll> next_generation(const set<ll>& pots) {
    set<ll> new_pots;
    for (ll pot = *pots.begin() - 2; pot <= *pots.rbegin() + 2; pot++) {
        string pattern;
        for (ll i = -2; i <= 2; i++) pattern += pots.count(pot + i) ? '#' : '.';
        if (rules.count(pattern)) new_pots.insert(pot);
    }
    return new_pots;
}

// The plants without their position
vector<ll> shape(const set<ll>& pots) {
    vector<ll> result;
    for (ll pot : pots) result.push_back(pot - *pots.begin());
    return result;
}

int main(int argc, char** argv) {
    vector<string> lines = read_lines(argv[1]);
    string initial = lines[0].substr(lines[0].find(": ") + 2);

    // Only the rules that grow a plant matter
    for (size_t i = 2; i < lines.size(); i++) {
        if (lines[i].back() == '#') rules.insert(lines[i].substr(0, 5));
    }

    set<ll> pots;
    for (size_t i = 0; i < initial.size(); i++) {
        if (initial[i] == '#') pots.insert(i);
    }
    const ll GENERATIONS = 50000000000LL;

    ll part_1_res = 0, part_2_res = 0;
    ll generation = 0;
    while (true) {
        set<ll> new_pots = next_generation(pots);
        generation++;

        ll total = accumulate(new_pots.begin(), new_pots.end(), 0LL);
        if (generation == 20) part_1_res = total;

        // Once the shape stops changing it only slides sideways every generation
        if (generation > 20 && shape(new_pots) == shape(pots)) {
            ll shift = *new_pots.begin() - *pots.begin();
            part_2_res = total + (GENERATIONS - generation) * shift * (ll)new_pots.size();
            break;
        }
        pots = new_pots;
    }

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
