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

ll grove_coordinates(const vector<ll> &numbers, ll key, int rounds) {
    int n = len(numbers);
    // Numbers repeat, so what moves around are their original positions
    vector<int> order(n);
    iota(all(order), 0);

    for (int round = 0; round < rounds; round++) {
        for (int i = 0; i < n; i++) {
            int position = find(all(order), i) - order.begin();
            order.erase(order.begin() + position);
            ll target = (position + numbers[i] * key) % (n - 1);
            if (target < 0) target += n - 1;
            order.insert(order.begin() + target, i);
        }
    }

    int zero = find(all(numbers), 0) - numbers.begin();
    int zero_position = find(all(order), zero) - order.begin();
    ll total = 0;
    for (int offset : {1000, 2000, 3000}) total += numbers[order[(zero_position + offset) % n]] * key;
    return total;
}

int main(int argc, char** argv) {
    fast;
    ifstream input_file(argv[1]);
    cin.rdbuf(input_file.rdbuf());

    vector<ll> numbers;
    ll number;
    while (cin >> number) numbers.PB(number);

    printf("Part 1 res: %lld\n", grove_coordinates(numbers, 1, 1));
    printf("Part 2 res: %lld\n", grove_coordinates(numbers, 811589153, 10));
    return 0;
}
