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

struct Monkey {
    ll number;
    string left, op, right;
};

map<string, Monkey> monkeys;

ll evaluate(const string &name) {
    const Monkey &monkey = monkeys[name];
    if (monkey.op == "") return monkey.number;
    ll left = evaluate(monkey.left);
    ll right = evaluate(monkey.right);
    if (monkey.op == "+") return left + right;
    if (monkey.op == "-") return left - right;
    if (monkey.op == "*") return left * right;
    return left / right;
}

bool depends_on_human(const string &name) {
    if (name == "humn") return true;
    const Monkey &monkey = monkeys[name];
    if (monkey.op == "") return false;
    return depends_on_human(monkey.left) || depends_on_human(monkey.right);
}

// Goes down the side with humn, undoing each operation so that name gives target
ll solve_human(const string &name, ll target) {
    if (name == "humn") return target;
    const Monkey &monkey = monkeys[name];
    if (depends_on_human(monkey.left)) {
        ll right = evaluate(monkey.right);
        if (monkey.op == "+") return solve_human(monkey.left, target - right);
        if (monkey.op == "-") return solve_human(monkey.left, target + right);
        if (monkey.op == "*") return solve_human(monkey.left, target / right);
        return solve_human(monkey.left, target * right);
    }
    ll left = evaluate(monkey.left);
    if (monkey.op == "+") return solve_human(monkey.right, target - left);
    if (monkey.op == "-") return solve_human(monkey.right, left - target);
    if (monkey.op == "*") return solve_human(monkey.right, target / left);
    return solve_human(monkey.right, left / target);
}

int main(int argc, char** argv) {
    fast;
    ifstream input_file(argv[1]);
    cin.rdbuf(input_file.rdbuf());

    string s;
    while (getline(cin, s)) {
        string name = s.substr(0, 4);
        stringstream rest(s.substr(6));
        string first, op, second;
        rest >> first >> op >> second;
        if (op == "") monkeys[name] = {stoll(first), "", "", ""};
        else monkeys[name] = {0, first, op, second};
    }

    ll res_a = evaluate("root");

    const Monkey &root = monkeys["root"];
    ll res_b;
    if (depends_on_human(root.left)) res_b = solve_human(root.left, evaluate(root.right));
    else res_b = solve_human(root.right, evaluate(root.left));

    printf("Part 1 res: %lld\n", res_a);
    printf("Part 2 res: %lld\n", res_b);
    return 0;
}
