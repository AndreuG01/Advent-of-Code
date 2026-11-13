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

int sign(int n) {
    return (n > 0) - (n < 0);
}

// Moves tail one step towards head, if they are no longer touching
void follow(const pi &head, pi &tail) {
    int dx = head.F - tail.F;
    int dy = head.S - tail.S;
    if (abs(dx) > 1 || abs(dy) > 1) {
        tail.F += sign(dx);
        tail.S += sign(dy);
    }
}

int simulate(const vector<pair<char, int>> &moves, int num_knots) {
    vector<pi> positions(num_knots, MP(0, 0));
    set<pi> tail_pos;
    tail_pos.insert(positions.back());

    for (auto [dir, steps] : moves) {
        for (int i = 0; i < steps; i++) {
            if (dir == 'U') positions[0].S++;
            else if (dir == 'D') positions[0].S--;
            else if (dir == 'R') positions[0].F++;
            else positions[0].F--;

            for (int j = 1; j < num_knots; j++) follow(positions[j - 1], positions[j]);
            tail_pos.insert(positions.back());
        }
    }
    return len(tail_pos);
}

int main(int argc, char** argv) {
    fast;
    ifstream input_file(argv[1]);
    cin.rdbuf(input_file.rdbuf());

    string s;
    smatch match;
    vector<pair<char, int>> moves;

    auto re = regex("(R|U|L|D) ([0-9]+)");
    while (getline(cin, s)) {
        regex_match(s, match, re);
        moves.PB(MP(match.str(1)[0], stoi(match.str(2))));
    }

    printf("Part 1 res: %d\n", simulate(moves, 2));
    printf("Part 2 res: %d\n", simulate(moves, 10));
    return 0;
}
