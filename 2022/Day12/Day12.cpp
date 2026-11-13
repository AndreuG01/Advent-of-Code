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
#include <regex>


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

template <class E> class SearchNode {
public:
    E e;
    int cost;

    SearchNode(E e, int cost = 0) : e{e}, cost{cost} {}

    bool operator<(const SearchNode<E>& other) const{
        return cost > other.cost; // Order is reversed to order nodes in increasing cost.
    }
};

// FIXME: Store any information of the edge here. If no info is needed leave it as this.
struct edgeInfo {
    int cost = 1;
};

template <class E> class Graph {
public:
    unordered_map<E, unordered_map<E, edgeInfo>> g;
    bool d;

    Graph(int n, bool directed = true) : d{directed} {
        g.reserve(n);
    }

    void addEdge(E a, E b, edgeInfo ei = edgeInfo()) { // edgeInfo is an optional parameter
        g[a][b] = ei;
        if (!d) g[b][a] = ei;
    }

    void removeEdge(E a, E b) {
        g[a].erase(a);
        if (!d) g[b].erase(a);
    }

    const unordered_map<E, edgeInfo>& childs (E e) const {
        return g.at(e);
    }

    int ucost(E start, const unordered_set<E>& goals) const {
        unordered_set<E> v {start}; // visited nodes
        priority_queue<SearchNode<E>> f; // frontier
        f.emplace(start);

        while (!f.empty()) {
            auto curr = f.top();
            f.pop();

            if (goals.count(curr.e)) return curr.cost;
            if (g.count(curr.e) == 0) continue; // nowhere to go from here

            for (auto const& [c, ei] : childs(curr.e)) {
                if (v.count(c) == 0) {
                    f.emplace(c, curr.cost + ei.cost); // Enqueue adjacent node
                    v.insert(c); // Add them to visited 
                }
            }
        }
        return -1;
    }
};

int height(char c) {
    if (c == 'S') return 'a';
    if (c == 'E') return 'z';
    return c;
}

int main(int argc, char** argv) {
    fast;
    ifstream input_file(argv[1]);
    cin.rdbuf(input_file.rdbuf());

    string s;
    vector<string> grid;
    while (getline(cin, s)) grid.PB(s);

    int rows = len(grid), columns = len(grid[0]);
    Graph<int> g(rows * columns);

    // The graph goes backwards from the end, so both parts can start from E:
    // going from a to b backwards is a forwards step from b to a
    int start = 0, end = 0;
    unordered_set<int> lowest;
    int moves[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            int node = i * columns + j;
            if (grid[i][j] == 'S') start = node;
            if (grid[i][j] == 'E') end = node;
            if (height(grid[i][j]) == 'a') lowest.insert(node);

            for (auto &move : moves) {
                int x = i + move[0], y = j + move[1];
                if (x < 0 || x >= rows || y < 0 || y >= columns) continue;
                if (height(grid[i][j]) <= height(grid[x][y]) + 1) g.addEdge(node, x * columns + y);
            }
        }
    }

    printf("Part 1 res: %d\n", g.ucost(end, {start}));
    printf("Part 2 res: %d\n", g.ucost(end, lowest));
    return 0;
}
