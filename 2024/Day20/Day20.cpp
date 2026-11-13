#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <functional>
#include <iostream>
#include <map>
#include <numeric>
#include <queue>
#include <random>
#include <regex>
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

vector<string> split(const string& s, char sep = ' ') {
    vector<string> parts;
    stringstream stream(s);
    string part;
    while (getline(stream, part, sep)) parts.push_back(part);
    return parts;
}

vector<vector<int>> distance_to;  // -1 for walls
vector<pair<int, int>> track;     // In the order of the race

// How many cheats of at most max_cheat moves save at least 100 picoseconds
int cheat_savings(int max_cheat) {
    int rows = distance_to.size(), cols = distance_to[0].size();
    int res = 0;
    // A cheat goes in a straight line through walls from one track tile to
    // another one at most max_cheat moves away (Manhattan distance). It saves
    // the part of the track it skips minus the moves the cheat itself takes.
    for (auto [x, y] : track) {
        for (int dx = -max_cheat; dx <= max_cheat; dx++) {
            int rest = max_cheat - abs(dx);
            for (int dy = -rest; dy <= rest; dy++) {
                int tx = x + dx, ty = y + dy;
                if (tx < 0 || tx >= rows || ty < 0 || ty >= cols || distance_to[tx][ty] < 0) continue;
                if (distance_to[tx][ty] - distance_to[x][y] - abs(dx) - abs(dy) >= 100) res++;
            }
        }
    }
    return res;
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    int rows = file_content.size(), cols = file_content[0].size();
    int x = 0, y = 0, end_x = 0, end_y = 0;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (file_content[i][j] == 'S') {
                x = i;
                y = j;
            } else if (file_content[i][j] == 'E') {
                end_x = i;
                end_y = j;
            }
        }
    }

    // There is a single path from S to E, so walk it and store how many
    // picoseconds it takes to reach every tile of the track
    distance_to.assign(rows, vector<int>(cols, -1));
    distance_to[x][y] = 0;
    track.push_back({x, y});
    int offsets[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    while (x != end_x || y != end_y) {
        for (auto& offset : offsets) {
            int nx = x + offset[0], ny = y + offset[1];
            if (file_content[nx][ny] != '#' && distance_to[nx][ny] < 0) {
                distance_to[nx][ny] = track.size();
                track.push_back({nx, ny});
                x = nx;
                y = ny;
                break;
            }
        }
    }

    cout << "Part 1 res: " << cheat_savings(2) << '\n';
    // Part 2: cheats can now last up to 20 picoseconds
    cout << "Part 2 res: " << cheat_savings(20) << '\n';
}
