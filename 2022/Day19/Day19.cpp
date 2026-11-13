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

struct Blueprint {
    int id, ore_ore, clay_ore, obsidian_ore, obsidian_clay, geode_ore, geode_obsidian;
};

int ceil_div(int a, int b) {
    return a <= 0 ? 0 : (a + b - 1) / b;
}

// Instead of going minute by minute, decide which robot to build next and jump to when it is ready.
// A geode robot is counted as all the geodes it will open, so geodes need no other state.
void search(const Blueprint &b, int time, int ore, int clay, int obsidian, int ore_robots, int clay_robots, int obsidian_robots, int geodes, int &best) {
    best = max(best, geodes);
    // Even building a geode robot every minute from now on would not be enough
    if (geodes + time * (time - 1) / 2 <= best) return;

    if (obsidian_robots > 0) {
        int wait = max(ceil_div(b.geode_ore - ore, ore_robots), ceil_div(b.geode_obsidian - obsidian, obsidian_robots)) + 1;
        if (wait < time) {
            search(b, time - wait, ore + ore_robots * wait - b.geode_ore, clay + clay_robots * wait,
                   obsidian + obsidian_robots * wait - b.geode_obsidian, ore_robots, clay_robots, obsidian_robots, geodes + time - wait, best);
        }
    }
    if (clay_robots > 0 && obsidian_robots < b.geode_obsidian) {
        int wait = max(ceil_div(b.obsidian_ore - ore, ore_robots), ceil_div(b.obsidian_clay - clay, clay_robots)) + 1;
        if (wait < time) {
            search(b, time - wait, ore + ore_robots * wait - b.obsidian_ore, clay + clay_robots * wait - b.obsidian_clay,
                   obsidian + obsidian_robots * wait, ore_robots, clay_robots, obsidian_robots + 1, geodes, best);
        }
    }
    // No need for more robots of a type than what can be spent in a minute
    if (clay_robots < b.obsidian_clay) {
        int wait = ceil_div(b.clay_ore - ore, ore_robots) + 1;
        if (wait < time) {
            search(b, time - wait, ore + ore_robots * wait - b.clay_ore, clay + clay_robots * wait,
                   obsidian + obsidian_robots * wait, ore_robots, clay_robots + 1, obsidian_robots, geodes, best);
        }
    }
    if (ore_robots < max({b.ore_ore, b.clay_ore, b.obsidian_ore, b.geode_ore})) {
        int wait = ceil_div(b.ore_ore - ore, ore_robots) + 1;
        if (wait < time) {
            search(b, time - wait, ore + ore_robots * wait - b.ore_ore, clay + clay_robots * wait,
                   obsidian + obsidian_robots * wait, ore_robots + 1, clay_robots, obsidian_robots, geodes, best);
        }
    }
}

int most_geodes(const Blueprint &b, int time) {
    int best = 0;
    search(b, time, 0, 0, 0, 1, 0, 0, 0, best);
    return best;
}

int main(int argc, char** argv) {
    fast;
    ifstream input_file(argv[1]);
    cin.rdbuf(input_file.rdbuf());

    // Every blueprint has 7 numbers, whatever the line breaks are
    string text((istreambuf_iterator<char>(cin)), istreambuf_iterator<char>());
    vector<int> nums;
    auto re = regex("[0-9]+");
    for (sregex_iterator it(text.begin(), text.end(), re), end; it != end; ++it) nums.PB(stoi(it->str()));

    vector<Blueprint> blueprints;
    for (int i = 0; i + 6 < len(nums); i += 7) {
        blueprints.PB({nums[i], nums[i + 1], nums[i + 2], nums[i + 3], nums[i + 4], nums[i + 5], nums[i + 6]});
    }

    int res_a = 0;
    for (auto &blueprint : blueprints) res_a += blueprint.id * most_geodes(blueprint, 24);

    int res_b = 1;
    for (int i = 0; i < min(3, len(blueprints)); i++) res_b *= most_geodes(blueprints[i], 32);

    printf("Part 1 res: %d\n", res_a);
    printf("Part 2 res: %d\n", res_b);
    return 0;
}
