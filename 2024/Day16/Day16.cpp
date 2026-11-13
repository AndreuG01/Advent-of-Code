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

typedef tuple<int, int, int, int> State;  // score, x, y, direction

const int INF = INT32_MAX;
int directions[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
vector<string> file_content;
int num_rows, num_cols;

int state_id(int x, int y, int direction) {
    return (x * num_cols + y) * 4 + direction;
}

// Cheapest cost of every (tile, facing) state from the sources. When searching
// backwards from E, moves go against the facing direction.
vector<int> state_costs(const vector<array<int, 3>>& sources, bool backwards) {
    vector<int> costs(num_rows * num_cols * 4, INF);
    priority_queue<State, vector<State>, greater<State>> queue;
    for (auto& source : sources) queue.push({0, source[0], source[1], source[2]});
    while (!queue.empty()) {
        auto [score, x, y, direction] = queue.top();
        queue.pop();
        if (costs[state_id(x, y, direction)] != INF) continue;
        costs[state_id(x, y, direction)] = score;

        // Moving one step, or turning 90 degrees on the spot
        int step = backwards ? -1 : 1;
        int nx = x + step * directions[direction][0], ny = y + step * directions[direction][1];
        if (file_content[nx][ny] != '#') queue.push({score + 1, nx, ny, direction});
        queue.push({score + 1000, x, y, (direction + 1) % 4});
        queue.push({score + 1000, x, y, (direction + 3) % 4});
    }
    return costs;
}

int main(int argc, char** argv) {
    file_content = read_lines(argv[1]);
    num_rows = file_content.size();
    num_cols = file_content[0].size();

    int start_x = 0, start_y = 0, end_x = 0, end_y = 0;
    for (int x = 0; x < num_rows; x++) {
        for (int y = 0; y < num_cols; y++) {
            if (file_content[x][y] == 'E') {
                end_x = x;
                end_y = y;
            } else if (file_content[x][y] == 'S') {
                start_x = x;
                start_y = y;
            }
        }
    }

    vector<int> from_start = state_costs({{start_x, start_y, 0}}, false);
    vector<array<int, 3>> ends;
    for (int direction = 0; direction < 4; direction++) ends.push_back({end_x, end_y, direction});
    vector<int> from_end = state_costs(ends, true);

    int best_score = INF;
    for (int direction = 0; direction < 4; direction++) {
        best_score = min(best_score, from_start[state_id(end_x, end_y, direction)]);
    }
    cout << "Part 1 res: " << best_score << '\n';

    // A state is on a best path when the cheapest way from S to it plus the
    // cheapest way from it to E adds up to the best score
    int part_2_res = 0;
    for (int x = 0; x < num_rows; x++) {
        for (int y = 0; y < num_cols; y++) {
            bool on_best_path = false;
            for (int direction = 0; direction < 4; direction++) {
                int id = state_id(x, y, direction);
                if (from_start[id] != INF && from_end[id] != INF && from_start[id] + from_end[id] == best_score) on_best_path = true;
            }
            if (on_best_path) part_2_res++;
        }
    }
    cout << "Part 2 res: " << part_2_res << '\n';
}
