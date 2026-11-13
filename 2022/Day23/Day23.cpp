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

// N, S, W, E, each with the three positions it needs free
const pi DIRECTIONS[4][3] = {
    {{-1, -1}, {-1, 0}, {-1, 1}},
    {{1, -1}, {1, 0}, {1, 1}},
    {{-1, -1}, {0, -1}, {1, -1}},
    {{-1, 1}, {0, 1}, {1, 1}}
};

bool has_elf(const set<pi> &elves, const pi &elf, const pi &offset) {
    return elves.count(MP(elf.F + offset.F, elf.S + offset.S)) > 0;
}

// Plays one round. Returns if any elf moved.
bool play_round(set<pi> &elves, int round) {
    map<pi, vector<pi>> proposals;
    for (auto &elf : elves) {
        bool alone = true;
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                if ((i != 0 || j != 0) && has_elf(elves, elf, MP(i, j))) alone = false;
            }
        }
        if (alone) continue;

        for (int k = 0; k < 4; k++) {
            auto &direction = DIRECTIONS[(round + k) % 4];
            if (!has_elf(elves, elf, direction[0]) && !has_elf(elves, elf, direction[1]) && !has_elf(elves, elf, direction[2])) {
                proposals[MP(elf.F + direction[1].F, elf.S + direction[1].S)].PB(elf);
                break;
            }
        }
    }

    bool moved = false;
    for (auto &[target, candidates] : proposals) {
        if (len(candidates) == 1) {
            elves.erase(candidates[0]);
            elves.insert(target);
            moved = true;
        }
    }
    return moved;
}

int main(int argc, char** argv) {
    fast;
    ifstream input_file(argv[1]);
    cin.rdbuf(input_file.rdbuf());

    string s;
    set<pi> elves;
    int row = 0;
    while (getline(cin, s)) {
        for (int column = 0; column < len(s); column++) {
            if (s[column] == '#') elves.insert(MP(row, column));
        }
        row++;
    }

    int res_a = 0;
    int round = 0;
    while (play_round(elves, round)) {
        round++;
        if (round == 10) {
            int min_row = INT_MAX, max_row = INT_MIN, min_column = INT_MAX, max_column = INT_MIN;
            for (auto &elf : elves) {
                min_row = min(min_row, elf.F);
                max_row = max(max_row, elf.F);
                min_column = min(min_column, elf.S);
                max_column = max(max_column, elf.S);
            }
            res_a = (max_row - min_row + 1) * (max_column - min_column + 1) - len(elves);
        }
    }

    printf("Part 1 res: %d\n", res_a);
    printf("Part 2 res: %d\n", round + 1);
    return 0;
}
