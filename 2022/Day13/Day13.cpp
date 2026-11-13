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

struct Packet {
    bool is_number;
    int number;
    vector<Packet> items;
};

Packet parse(const string &s, int &i) {
    Packet packet;
    if (s[i] == '[') {
        packet.is_number = false;
        i++;
        while (s[i] != ']') {
            if (s[i] == ',') i++;
            else packet.items.PB(parse(s, i));
        }
        i++;
    } else {
        packet.is_number = true;
        packet.number = 0;
        while (isdigit((unsigned char)s[i])) packet.number = packet.number * 10 + (s[i++] - '0');
    }
    return packet;
}

Packet parse_line(const string &s) {
    int i = 0;
    return parse(s, i);
}

// Negative if a goes first, positive if b goes first, 0 if they are the same
int compare(const Packet &a, const Packet &b) {
    if (a.is_number && b.is_number) return a.number - b.number;
    if (a.is_number) {
        Packet wrapped{false, 0, {a}};
        return compare(wrapped, b);
    }
    if (b.is_number) {
        Packet wrapped{false, 0, {b}};
        return compare(a, wrapped);
    }
    for (int i = 0; i < len(a.items) && i < len(b.items); i++) {
        int res = compare(a.items[i], b.items[i]);
        if (res != 0) return res;
    }
    return len(a.items) - len(b.items);
}

int main(int argc, char** argv) {
    fast;
    ifstream input_file(argv[1]);
    cin.rdbuf(input_file.rdbuf());

    string s;
    vector<Packet> packets;
    while (getline(cin, s)) {
        if (s != "") packets.PB(parse_line(s));
    }

    int res_a = 0;
    for (int i = 0; i + 1 < len(packets); i += 2) {
        if (compare(packets[i], packets[i + 1]) < 0) res_a += i / 2 + 1;
    }

    // No need to sort: a divider's position is how many packets go before it
    Packet divider_1 = parse_line("[[2]]");
    Packet divider_2 = parse_line("[[6]]");
    int position_1 = 1, position_2 = 2;
    for (auto &packet : packets) {
        if (compare(packet, divider_1) < 0) position_1++;
        if (compare(packet, divider_2) < 0) position_2++;
    }

    printf("Part 1 res: %d\n", res_a);
    printf("Part 2 res: %d\n", position_1 * position_2);
    return 0;
}
