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

vector<vector<int>> dist;
vector<int> useful;  // the valves with flow, as indexes in dist
vector<int> flows;   // flow of every valve

// Tries every order of opening valves, keeping the best pressure for each set of opened valves
void search(int valve, int time_left, int opened, int pressure, map<int, int> &best) {
    best[opened] = max(best[opened], pressure);
    for (int i = 0; i < len(useful); i++) {
        if (opened & (1 << i)) continue;
        int remaining = time_left - dist[valve][useful[i]] - 1;
        if (remaining <= 0) continue;
        search(useful[i], remaining, opened | (1 << i), pressure + remaining * flows[useful[i]], best);
    }
}

int main(int argc, char** argv) {
    fast;
    ifstream input_file(argv[1]);
    cin.rdbuf(input_file.rdbuf());

    string s;
    smatch match;
    auto re = regex("Valve ([A-Z]+) has flow rate=([0-9]+); tunnels? leads? to valves? (.*)");
    auto re_name = regex("[A-Z]+");
    map<string, int> index;
    vector<vector<string>> tunnels;
    while (getline(cin, s)) {
        regex_match(s, match, re);
        index[match.str(1)] = len(flows);
        flows.PB(stoi(match.str(2)));
        string targets = match.str(3);
        vector<string> names;
        for (sregex_iterator it(targets.begin(), targets.end(), re_name), end; it != end; ++it) names.PB(it->str());
        tunnels.PB(names);
    }

    // Floyd-Warshall: time from every valve to every other one
    int n = len(flows);
    dist.assign(n, vector<int>(n, 1000000));
    for (int i = 0; i < n; i++) {
        dist[i][i] = 0;
        for (auto &name : tunnels[i]) dist[i][index[name]] = 1;
    }
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
            }
        }
    }

    for (int i = 0; i < n; i++) {
        if (flows[i] > 0) useful.PB(i);
    }

    map<int, int> best_alone;
    search(index["AA"], 30, 0, 0, best_alone);
    int res_a = 0;
    for (auto &[opened, pressure] : best_alone) res_a = max(res_a, pressure);

    // Part 2: you and the elephant open different valves, so look for two sets with nothing in common
    map<int, int> best_pair;
    search(index["AA"], 26, 0, 0, best_pair);
    vector<pi> options(all(best_pair));
    int res_b = 0;
    for (int i = 0; i < len(options); i++) {
        for (int j = i; j < len(options); j++) {
            if ((options[i].F & options[j].F) == 0) res_b = max(res_b, options[i].S + options[j].S);
        }
    }

    printf("Part 1 res: %d\n", res_a);
    printf("Part 2 res: %d\n", res_b);
    return 0;
}
