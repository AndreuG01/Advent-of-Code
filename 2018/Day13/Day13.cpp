#include <algorithm>
#include <array>
#include <cctype>
#include <cstdint>
#include <deque>
#include <fstream>
#include <functional>
#include <iostream>
#include <map>
#include <numeric>
#include <queue>
#include <set>
#include <sstream>
#include <string>
#include <tuple>
#include <vector>
using namespace std;

typedef long long ll;

string read_text(const char* path) {
    ifstream file(path);
    stringstream buffer;
    buffer << file.rdbuf();
    string text = buffer.str();
    while (!text.empty() && isspace((unsigned char)text.back())) text.pop_back();
    return text;
}

vector<string> read_lines(const char* path) {
    stringstream text(read_text(path));
    vector<string> lines;
    string line;
    while (getline(text, line)) lines.push_back(line);
    return lines;
}

// Every integer in a line, with its sign when it has one
vector<ll> numbers_in(const string& line) {
    vector<ll> numbers;
    size_t i = 0;
    while (i < line.size()) {
        bool negative = line[i] == '-' && i + 1 < line.size() && isdigit((unsigned char)line[i + 1]);
        if (isdigit((unsigned char)line[i]) || negative) {
            size_t end = i + (negative ? 1 : 0);
            ll value = 0;
            while (end < line.size() && isdigit((unsigned char)line[end])) value = value * 10 + (line[end++] - '0');
            numbers.push_back(negative ? -value : value);
            i = end;
        } else {
            i++;
        }
    }
    return numbers;
}

struct Cart {
    int x, y, dx, dy;
    int turns = 0;
    bool crashed = false;
};

vector<string> grid;

void move_cart(Cart& cart) {
    cart.x += cart.dx;
    cart.y += cart.dy;
    char track = grid[cart.y][cart.x];
    int dx = cart.dx, dy = cart.dy;
    if (track == '/') {
        cart.dx = -dy;
        cart.dy = -dx;
    } else if (track == '\\') {
        cart.dx = dy;
        cart.dy = dx;
    } else if (track == '+') {
        // Left, straight, right, and again
        if (cart.turns % 3 == 0) {
            cart.dx = dy;
            cart.dy = -dx;
        } else if (cart.turns % 3 == 2) {
            cart.dx = -dy;
            cart.dy = dx;
        }
        cart.turns++;
    }
}

int main(int argc, char** argv) {
    // Not trimmed at the start: the spaces there are part of the map
    grid = read_lines(argv[1]);

    vector<Cart> carts;
    for (int y = 0; y < (int)grid.size(); y++) {
        for (int x = 0; x < (int)grid[y].size(); x++) {
            char cell = grid[y][x];
            if (cell == '^') carts.push_back({x, y, 0, -1});
            if (cell == '>') carts.push_back({x, y, 1, 0});
            if (cell == 'v') carts.push_back({x, y, 0, 1});
            if (cell == '<') carts.push_back({x, y, -1, 0});
        }
    }

    string first_crash;
    while (carts.size() > 1) {
        // Carts move in reading order
        sort(carts.begin(), carts.end(), [](const Cart& a, const Cart& b) {
            return make_pair(a.y, a.x) < make_pair(b.y, b.x);
        });
        for (size_t i = 0; i < carts.size(); i++) {
            Cart& cart = carts[i];
            if (cart.crashed) continue;
            move_cart(cart);
            for (size_t j = 0; j < carts.size(); j++) {
                Cart& other = carts[j];
                if (i != j && !other.crashed && other.x == cart.x && other.y == cart.y) {
                    cart.crashed = true;
                    other.crashed = true;
                    if (first_crash.empty()) first_crash = to_string(cart.x) + "," + to_string(cart.y);
                }
            }
        }
        carts.erase(remove_if(carts.begin(), carts.end(), [](const Cart& cart) { return cart.crashed; }), carts.end());
    }

    cout << "Part 1 res: " << first_crash << endl;
    cout << "Part 2 res: " << carts[0].x << "," << carts[0].y << endl;
}
