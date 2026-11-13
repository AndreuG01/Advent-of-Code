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

const int WIDE = 7;
const int PROFILE_ROWS = 32;

// Each rock as its cells, from its bottom left corner
const vector<vector<pi>> ROCKS = {
    {{0, 0}, {1, 0}, {2, 0}, {3, 0}},
    {{1, 0}, {0, 1}, {1, 1}, {2, 1}, {1, 2}},
    {{0, 0}, {1, 0}, {2, 0}, {2, 1}, {2, 2}},
    {{0, 0}, {0, 1}, {0, 2}, {0, 3}},
    {{0, 0}, {1, 0}, {0, 1}, {1, 1}}
};

bool fits(const vector<pi> &rock, int x, int y, const vector<int> &chamber) {
    for (auto &cell : rock) {
        int cell_x = x + cell.F, cell_y = y + cell.S;
        if (cell_x < 0 || cell_x >= WIDE || cell_y < 0) return false;
        if (cell_y < len(chamber) && (chamber[cell_y] & (1 << cell_x))) return false;
    }
    return true;
}

ll tower_height(const string &jets, ll total_rocks) {
    vector<int> chamber;  // every row is a bitmask of its cells
    map<string, pair<ll, ll>> seen;
    ll rock_num = 0;
    ll skipped_height = 0;
    int jet = 0;

    while (rock_num < total_rocks) {
        const vector<pi> &rock = ROCKS[rock_num % 5];
        int x = 2, y = len(chamber) + 3;
        while (true) {
            int push = jets[jet] == '>' ? 1 : -1;
            jet = (jet + 1) % len(jets);
            if (fits(rock, x + push, y, chamber)) x += push;
            if (!fits(rock, x, y - 1, chamber)) break;
            y--;
        }
        for (auto &cell : rock) {
            while (len(chamber) <= y + cell.S) chamber.PB(0);
            chamber[y + cell.S] |= 1 << (x + cell.F);
        }
        rock_num++;

        // Same rock, same jet and same top of the tower: everything repeats from here, so skip whole cycles
        if (skipped_height == 0 && len(chamber) >= PROFILE_ROWS) {
            string key = to_string(rock_num % 5) + "," + to_string(jet);
            for (int i = 1; i <= PROFILE_ROWS; i++) key += "," + to_string(chamber[len(chamber) - i]);
            if (seen.count(key)) {
                ll cycle_rocks = rock_num - seen[key].F;
                ll cycle_height = len(chamber) - seen[key].S;
                ll cycles = (total_rocks - rock_num) / cycle_rocks;
                rock_num += cycles * cycle_rocks;
                skipped_height = cycles * cycle_height;
            } else {
                seen[key] = MP(rock_num, (ll)len(chamber));
            }
        }
    }
    return len(chamber) + skipped_height;
}

int main(int argc, char** argv) {
    fast;
    ifstream input_file(argv[1]);
    cin.rdbuf(input_file.rdbuf());

    string jets;
    getline(cin, jets);

    printf("Part 1 res: %lld\n", tower_height(jets, 2022));
    printf("Part 2 res: %lld\n", tower_height(jets, 1000000000000LL));
    return 0;
}
