#include <algorithm>
#include <array>
#include <climits>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <fstream>
#include <functional>
#include <iomanip>
#include <iostream>
#include <map>
#include <numeric>
#include <queue>
#include <regex>
#include <set>
#include <sstream>
#include <stack>
#include <string>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <vector>
using namespace std;

typedef long long ll;
typedef vector<int> vi;
typedef pair<int, int> pi;

#define F first
#define S second
#define PB push_back
#define MP make_pair

#define endl '\n'
#define len(s) (int)s.size()
#define print(x) cout<<x<<'\n';
#define REP(i, a, b) for (int i = 0; i <= b; i++)
#define all(a) (a).begin(), (a).end()
#define print_big(x) cout << fixed << setprecision(0) << x << endl;
#define line(x) getline(cin, x)
#define string_lowercase(s) transform(s.begin(), s.end(), s.begin(), ::tolower);
#define char_tolower(c) if ('a' <= c && c <= 'z') c += 32
#define char_toupper(c) if ('a' <= c && c <= 'z') c -= 32

#define fast ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);

ll mod = 1000000007;

vector<string> screen(6, string(40, '.'));

void draw(int cycle, int val) {
    int row = (cycle - 1) / 40 % 6;
    int column = (cycle - 1) % 40;
    if (abs(column - val) <= 1) screen[row][column] = '#';
}

// The screen shows letters 4 wide and 6 tall, with 1 empty column between them
string read_letters() {
    map<string, string> font = {
        {".##.#..##..######..##..#", "A"}, {"###.#..####.#..##..####.", "B"},
        {".##.#..##...#...#..#.##.", "C"}, {"#####...###.#...#...####", "E"},
        {"#####...###.#...#...#...", "F"}, {".##.#..##...#.###..#.###", "G"},
        {"#..##..######..##..##..#", "H"}, {"..##...#...#...##..#.##.", "J"},
        {"#..##.#.##..#.#.#.#.#..#", "K"}, {"#...#...#...#...#...####", "L"},
        {".##.#..##..##..##..#.##.", "O"}, {"###.#..##..####.#...#...", "P"},
        {"###.#..##..####.#.#.#..#", "R"}, {".####...#....##....####.", "S"},
        {"#..##..##..##..##..#.##.", "U"}, {"####...#..#..#..#...####", "Z"}
    };
    string letters;
    for (int start = 0; start < 40; start += 5) {
        string shape;
        for (int row = 0; row < 6; row++) shape += screen[row].substr(start, 4);
        letters += font.count(shape) ? font[shape] : "?";
    }
    return letters;
}

int main(int argc, char** argv) {
    fast;
    ifstream input_file(argv[1]);
    cin.rdbuf(input_file.rdbuf());

    string s;
    smatch match;
    auto re = regex("addx (-?[0-9]+)");

    int cycles = 0;
    int target_cycles = 20;
    int num_register = 1;
    int total = 0;

    auto tick = [&]() {
        cycles += 1;
        draw(cycles, num_register);
        if (cycles == target_cycles) {
            total += cycles * num_register;
            target_cycles += 40;
        }
    };

    while (getline(cin, s)) {
        regex_match(s, match, re);
        if (match.str(0) != "") {
            tick();
            tick();
            num_register += stoi(match.str(1));
        } else {
            tick();
        }
    }

    cout << "Part 1 res: " << total << endl;
    cout << "Part 2 res: " << read_letters() << endl;
    return 0;
}
