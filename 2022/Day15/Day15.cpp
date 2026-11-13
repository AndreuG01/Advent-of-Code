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

struct Sensor {
    ll x, y, bx, by, radius;
};

bool covered(const vector<Sensor> &sensors, ll x, ll y) {
    for (auto &sensor : sensors) {
        if (abs(sensor.x - x) + abs(sensor.y - y) <= sensor.radius) return true;
    }
    return false;
}

int main(int argc, char** argv) {
    fast;
    ifstream input_file(argv[1]);
    cin.rdbuf(input_file.rdbuf());

    string s;
    vector<Sensor> sensors;
    auto re = regex("-?[0-9]+");
    while (getline(cin, s)) {
        vector<ll> nums;
        for (sregex_iterator it(s.begin(), s.end(), re), end; it != end; ++it) nums.PB(stoll(it->str()));
        sensors.PB({nums[0], nums[1], nums[2], nums[3], abs(nums[0] - nums[2]) + abs(nums[1] - nums[3])});
    }

    bool is_example = string(argv[1]).find("example") != string::npos;
    ll target_y = is_example ? 10 : 2000000;
    ll limit = is_example ? 20 : 4000000;

    // Part 1: join the ranges each sensor covers in the row
    vector<pair<ll, ll>> ranges;
    for (auto &sensor : sensors) {
        ll reach = sensor.radius - abs(sensor.y - target_y);
        if (reach >= 0) ranges.PB(MP(sensor.x - reach, sensor.x + reach));
    }
    sort(all(ranges));
    ll res_a = 0;
    ll covered_to = LLONG_MIN;
    for (auto [from, to] : ranges) {
        from = max(from, covered_to + 1);
        if (from <= to) {
            res_a += to - from + 1;
            covered_to = to;
        }
    }
    set<ll> beacons_in_row;
    for (auto &sensor : sensors) {
        if (sensor.by == target_y) beacons_in_row.insert(sensor.bx);
    }
    res_a -= len(beacons_in_row);

    // Part 2: there is only one free spot, so it touches the outside edge of several sensors.
    // Those edges are diagonals, y = x + a or y = -x + b, so try where they cross.
    vector<ll> rising, falling;
    for (auto &sensor : sensors) {
        ll edge = sensor.radius + 1;
        rising.PB(sensor.y - sensor.x + edge);
        rising.PB(sensor.y - sensor.x - edge);
        falling.PB(sensor.y + sensor.x + edge);
        falling.PB(sensor.y + sensor.x - edge);
    }
    ll res_b = 0;
    for (ll a : rising) {
        for (ll b : falling) {
            if ((b - a) % 2 != 0) continue;
            ll x = (b - a) / 2;
            ll y = (a + b) / 2;
            if (x >= 0 && x <= limit && y >= 0 && y <= limit && !covered(sensors, x, y)) {
                res_b = x * 4000000 + y;
            }
        }
    }

    printf("Part 1 res: %lld\n", res_a);
    printf("Part 2 res: %lld\n", res_b);
    return 0;
}
