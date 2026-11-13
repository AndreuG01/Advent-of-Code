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

const int WIDTH = 1000;

// Drops one unit of sand from 500,0. Returns where it stops.
pi drop_sand(const vector<vector<bool>> &blocked, int max_y) {
    int x = 500, y = 0;
    while (y < max_y) {
        if (!blocked[y + 1][x]) y++;
        else if (!blocked[y + 1][x - 1]) { y++; x--; }
        else if (!blocked[y + 1][x + 1]) { y++; x++; }
        else break;
    }
    return MP(x, y);
}

int main(int argc, char** argv) {
    fast;
    ifstream input_file(argv[1]);
    cin.rdbuf(input_file.rdbuf());

    string s;
    vector<vector<pi>> paths;
    int lowest = 0;
    while (getline(cin, s)) {
        vector<pi> path;
        auto re = regex("([0-9]+),([0-9]+)");
        for (sregex_iterator it(s.begin(), s.end(), re), end; it != end; ++it) {
            path.PB(MP(stoi(it->str(1)), stoi(it->str(2))));
            lowest = max(lowest, path.back().S);
        }
        paths.PB(path);
    }

    // The floor of part 2 is at lowest + 2, so sand can stop at lowest + 1
    int max_y = lowest + 1;
    vector<vector<bool>> rocks(max_y + 2, vector<bool>(WIDTH, false));
    for (auto &path : paths) {
        for (int i = 0; i + 1 < len(path); i++) {
            for (int x = min(path[i].F, path[i + 1].F); x <= max(path[i].F, path[i + 1].F); x++) {
                for (int y = min(path[i].S, path[i + 1].S); y <= max(path[i].S, path[i + 1].S); y++) {
                    rocks[y][x] = true;
                }
            }
        }
    }

    // Part 1 ends with the first sand passing every rock
    auto blocked = rocks;
    int res_a = 0;
    while (true) {
        pi sand = drop_sand(blocked, max_y);
        if (sand.S >= max_y) break;
        blocked[sand.S][sand.F] = true;
        res_a++;
    }

    blocked = rocks;
    int res_b = 0;
    while (true) {
        pi sand = drop_sand(blocked, max_y);
        blocked[sand.S][sand.F] = true;
        res_b++;
        if (sand == MP(500, 0)) break;
    }

    printf("Part 1 res: %d\n", res_a);
    printf("Part 2 res: %d\n", res_b);
    return 0;
}
