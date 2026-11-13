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

typedef array<int, 3> Vec;

Vec negate_vec(const Vec &a) { return {-a[0], -a[1], -a[2]}; }
Vec add(const Vec &a, const Vec &b) { return {a[0] + b[0], a[1] + b[1], a[2] + b[2]}; }
Vec scale(const Vec &a, int k) { return {a[0] * k, a[1] * k, a[2] * k}; }
int dot(const Vec &a, const Vec &b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }

// A face of the cube, with its place in the map and how it sits in 3D:
// right and down are the map directions, and normal points out of the cube
struct Face {
    int row, column;
    Vec right, down, normal;
};

const int DI[4] = {0, 1, 0, -1};
const int DJ[4] = {1, 0, -1, 0};

vector<string> board;

char tile(int i, int j) {
    if (i < 0 || i >= len(board) || j < 0 || j >= len(board[i])) return ' ';
    return board[i][j];
}

vector<pair<int, char>> parse_path(const string &path) {
    vector<pair<int, char>> steps;  // how much to walk, and where to turn afterwards
    int number = 0;
    for (char c : path) {
        if (isdigit((unsigned char)c)) {
            number = number * 10 + (c - '0');
        } else {
            steps.PB(MP(number, c));
            number = 0;
        }
    }
    steps.PB(MP(number, ' '));
    return steps;
}

int password(int i, int j, int facing) {
    return 1000 * (i + 1) + 4 * (j + 1) + facing;
}

int walk_flat(const vector<pair<int, char>> &steps) {
    int i = 0, j = board[0].find('.'), facing = 0;
    for (auto [number, turn] : steps) {
        for (int k = 0; k < number; k++) {
            int next_i = i, next_j = j;
            // Keep going around the map until coming back to a tile
            do {
                next_i = (next_i + DI[facing] + len(board)) % len(board);
                next_j = (next_j + DJ[facing] + len(board[0])) % len(board[0]);
            } while (tile(next_i, next_j) == ' ');
            if (tile(next_i, next_j) == '#') break;
            i = next_i;
            j = next_j;
        }
        if (turn == 'R') facing = (facing + 1) % 4;
        if (turn == 'L') facing = (facing + 3) % 4;
    }
    return password(i, j, facing);
}

// Folds the map: walking over an edge of a face turns right, down and normal around that edge
vector<Face> fold_cube(int size) {
    vector<Face> faces;
    set<pi> seen;
    Face first = {0, (int)board[0].find_first_not_of(' ') / size, {1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
    faces.PB(first);
    seen.insert(MP(first.row, first.column));
    for (int current = 0; current < len(faces); current++) {
        Face face = faces[current];
        for (int direction = 0; direction < 4; direction++) {
            int row = face.row + DI[direction], column = face.column + DJ[direction];
            if (tile(row * size, column * size) == ' ' || seen.count(MP(row, column))) continue;
            Face next = {row, column, face.right, face.down, face.normal};
            if (direction == 0) { next.normal = face.right; next.right = negate_vec(face.normal); }
            if (direction == 1) { next.normal = face.down; next.down = negate_vec(face.normal); }
            if (direction == 2) { next.normal = negate_vec(face.right); next.right = face.normal; }
            if (direction == 3) { next.normal = negate_vec(face.down); next.down = face.normal; }
            faces.PB(next);
            seen.insert(MP(row, column));
        }
    }
    return faces;
}

int walk_cube(const vector<pair<int, char>> &steps) {
    int tiles = 0;
    for (auto &row : board) {
        for (char c : row) {
            if (c != ' ') tiles++;
        }
    }
    int size = sqrt(tiles / 6);
    vector<Face> faces = fold_cube(size);

    int i = 0, j = board[0].find('.'), facing = 0;
    for (auto [number, turn] : steps) {
        for (int k = 0; k < number; k++) {
            int next_i = i + DI[facing], next_j = j + DJ[facing], next_facing = facing;
            bool same_face = next_i >= 0 && next_j >= 0 && next_i / size == i / size && next_j / size == j / size;
            if (!same_face) {
                Face face = faces[0];
                for (auto &candidate : faces) {
                    if (candidate.row == i / size && candidate.column == j / size) face = candidate;
                }
                Vec heading = facing == 0 ? face.right : facing == 1 ? face.down : facing == 2 ? negate_vec(face.right) : negate_vec(face.down);
                // Over the edge, the new face looks where we were heading and we now go against the old normal
                Face other = faces[0];
                for (auto &candidate : faces) {
                    if (candidate.normal == heading) other = candidate;
                }
                Vec new_heading = negate_vec(face.normal);

                // Tiles use doubled coordinates from the centre of the face, so that they are always integers
                Vec position = add(scale(face.right, 2 * (j % size) + 1 - size), scale(face.down, 2 * (i % size) + 1 - size));
                Vec along_edge = add(position, scale(heading, -dot(position, heading)));
                Vec arrival = add(along_edge, scale(new_heading, 1 - size));
                next_i = other.row * size + (dot(arrival, other.down) + size - 1) / 2;
                next_j = other.column * size + (dot(arrival, other.right) + size - 1) / 2;

                if (new_heading == other.right) next_facing = 0;
                else if (new_heading == other.down) next_facing = 1;
                else if (new_heading == negate_vec(other.right)) next_facing = 2;
                else next_facing = 3;
            }
            if (tile(next_i, next_j) == '#') break;
            i = next_i;
            j = next_j;
            facing = next_facing;
        }
        if (turn == 'R') facing = (facing + 1) % 4;
        if (turn == 'L') facing = (facing + 3) % 4;
    }
    return password(i, j, facing);
}

int main(int argc, char** argv) {
    fast;
    ifstream input_file(argv[1]);
    cin.rdbuf(input_file.rdbuf());

    string s, path;
    while (getline(cin, s)) {
        if (s == "") {
            getline(cin, path);
            break;
        }
        board.PB(s);
    }
    int width = 0;
    for (auto &row : board) width = max(width, len(row));
    for (auto &row : board) row.resize(width, ' ');

    auto steps = parse_path(path);

    printf("Part 1 res: %d\n", walk_flat(steps));
    printf("Part 2 res: %d\n", walk_cube(steps));
    return 0;
}
