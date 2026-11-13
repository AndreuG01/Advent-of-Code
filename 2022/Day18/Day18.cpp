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

typedef array<int, 3> Cube;

const int MOVES[6][3] = {{1, 0, 0}, {-1, 0, 0}, {0, 1, 0}, {0, -1, 0}, {0, 0, 1}, {0, 0, -1}};

Cube moved(const Cube &cube, int direction) {
    return {cube[0] + MOVES[direction][0], cube[1] + MOVES[direction][1], cube[2] + MOVES[direction][2]};
}

int main(int argc, char** argv) {
    fast;
    ifstream input_file(argv[1]);
    cin.rdbuf(input_file.rdbuf());

    string s;
    set<Cube> cubes;
    int lowest = INT_MAX, highest = INT_MIN;
    while (getline(cin, s)) {
        Cube cube;
        sscanf(s.c_str(), "%d,%d,%d", &cube[0], &cube[1], &cube[2]);
        cubes.insert(cube);
        for (int value : cube) {
            lowest = min(lowest, value);
            highest = max(highest, value);
        }
    }

    int res_a = 0;
    for (auto &cube : cubes) {
        for (int direction = 0; direction < 6; direction++) {
            if (!cubes.count(moved(cube, direction))) res_a++;
        }
    }

    // Part 2: flood the air from outside the droplet, counting each time the water touches lava
    lowest -= 1;
    highest += 1;
    int res_b = 0;
    Cube start = {lowest, lowest, lowest};
    set<Cube> water = {start};
    queue<Cube> pending;
    pending.push(start);
    while (!pending.empty()) {
        Cube current = pending.front();
        pending.pop();
        for (int direction = 0; direction < 6; direction++) {
            Cube next = moved(current, direction);
            bool outside = false;
            for (int value : next) {
                if (value < lowest || value > highest) outside = true;
            }
            if (outside) continue;
            if (cubes.count(next)) {
                res_b++;
            } else if (!water.count(next)) {
                water.insert(next);
                pending.push(next);
            }
        }
    }

    printf("Part 1 res: %d\n", res_a);
    printf("Part 2 res: %d\n", res_b);
    return 0;
}
