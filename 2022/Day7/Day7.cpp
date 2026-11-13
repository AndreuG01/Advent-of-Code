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


class Directory {
    public:
        string dir_name;
        Directory *parent;
        vector<Directory*> dirs;
        vector<int> files;

        Directory(const string &name, Directory *parent_dir) {
            dir_name = name;
            parent = parent_dir;
        }

        // Names repeat in different places of the tree, so only look among the children
        Directory *find_child(const string &name) {
            for (auto child : dirs) {
                if (child->dir_name == name) return child;
            }
            return nullptr;
        }

        int size_files_dir(vector<int> &all_sizes) {
            int res = 0;
            for (auto file : files) res += file;
            for (auto dir : dirs) res += dir->size_files_dir(all_sizes);
            all_sizes.PB(res);
            return res;
        }
};


int main(int argc, char** argv) {
    fast;
    ifstream input_file(argv[1]);
    cin.rdbuf(input_file.rdbuf());

    string s;
    smatch match;
    auto re_dir = regex("dir ([a-z]+)");
    auto re_file = regex("([0-9]+) ([a-z]+).?([a-z]+)?");
    auto re_dir_name = regex("\\$ cd (.+)");

    Directory root = Directory("/", nullptr);
    Directory *curr_dir = &root;

    while (getline(cin, s)) {
        if (s[0] == '$') {
            regex_match(s, match, re_dir_name);
            if (match.str(0) != "") {
                if (match.str(1) == "/") curr_dir = &root;
                else if (match.str(1) == "..") curr_dir = curr_dir->parent;
                else curr_dir = curr_dir->find_child(match.str(1));
            }
        } else if ('1' <= s[0] && s[0] <= '9') {
            regex_match(s, match, re_file);
            curr_dir->files.PB(stoi(match.str(1)));
        } else {
            regex_match(s, match, re_dir);
            curr_dir->dirs.PB(new Directory(match.str(1), curr_dir));
        }
    }

    vector<int> all_sizes;
    int used = root.size_files_dir(all_sizes);

    int res_a = 0;
    for (auto size : all_sizes) {
        if (size <= 100000) res_a += size;
    }

    // The disk has 70000000, and the update needs 30000000 free
    int to_free = 30000000 - (70000000 - used);
    int res_b = used;
    for (auto size : all_sizes) {
        if (size >= to_free) res_b = min(res_b, size);
    }

    printf("Part 1 res: %d\n", res_a);
    printf("Part 2 res: %d\n", res_b);

    return 0;
}
