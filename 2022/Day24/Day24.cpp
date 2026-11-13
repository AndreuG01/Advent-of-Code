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

vector<string> valley;
int rows, columns;

// The blizzards never change, so look back in the map instead of moving them
bool is_free(int row, int column, int time) {
    if (row < 0 || row >= rows || valley[row][column] == '#') return false;
    if (row == 0 || row == rows - 1) return true;  // the blizzards never reach the entrance and the exit

    int height = rows - 2, width = columns - 2;
    int r = row - 1, c = column - 1;
    if (valley[row][1 + ((c - time) % width + width) % width] == '>') return false;
    if (valley[row][1 + (c + time) % width] == '<') return false;
    if (valley[1 + ((r - time) % height + height) % height][column] == 'v') return false;
    if (valley[1 + (r + time) % height][column] == '^') return false;
    return true;
}

// Breadth first search, minute by minute. Returns the minute of arrival.
int travel(pi from, pi to, int time) {
    int moves[5][2] = {{0, 0}, {1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    set<pi> positions = {from};
    while (true) {
        time++;
        set<pi> next_positions;
        for (auto &position : positions) {
            for (auto &move : moves) {
                int row = position.F + move[0], column = position.S + move[1];
                if (is_free(row, column, time)) next_positions.insert(MP(row, column));
            }
        }
        if (next_positions.count(to)) return time;
        positions = next_positions;
    }
}

int main(int argc, char** argv) {
    fast;
    ifstream input_file(argv[1]);
    cin.rdbuf(input_file.rdbuf());

    string s;
    while (getline(cin, s)) valley.PB(s);
    rows = len(valley);
    columns = len(valley[0]);

    pi start = MP(0, (int)valley[0].find('.'));
    pi goal = MP(rows - 1, (int)valley[rows - 1].find('.'));

    int res_a = travel(start, goal, 0);
    int back = travel(goal, start, res_a);
    int res_b = travel(start, goal, back);

    printf("Part 1 res: %d\n", res_a);
    printf("Part 2 res: %d\n", res_b);
    return 0;
}
