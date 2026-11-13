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

ll snafu_to_decimal(const string &snafu) {
    ll number = 0;
    for (char c : snafu) {
        int digit = c == '=' ? -2 : c == '-' ? -1 : c - '0';
        number = number * 5 + digit;
    }
    return number;
}

string decimal_to_snafu(ll number) {
    string snafu;
    while (number > 0) {
        // The digits go from -2 to 2, so shift by 2 to use a normal base 5 digit
        int digit = (number + 2) % 5 - 2;
        snafu = "=-012"[digit + 2] + snafu;
        number = (number + 2) / 5;
    }
    return snafu;
}

int main(int argc, char** argv) {
    fast;
    ifstream input_file(argv[1]);
    cin.rdbuf(input_file.rdbuf());

    string s;
    ll total = 0;
    while (getline(cin, s)) total += snafu_to_decimal(s);

    cout << "Part 1 res: " << decimal_to_snafu(total) << endl;
    // Day 25 has no puzzle for part 2
    cout << "Part 2 res: 0" << endl;
    return 0;
}
