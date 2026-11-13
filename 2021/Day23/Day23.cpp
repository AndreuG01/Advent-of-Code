#include <algorithm>
#include <array>
#include <cctype>
#include <cstdlib>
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
#include <unordered_map>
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

vector<ll> find_numbers(const string& s) {
    // Every integer in the text, with its sign
    vector<ll> numbers;
    size_t i = 0;
    while (i < s.size()) {
        bool negative = s[i] == '-' && i + 1 < s.size() && isdigit((unsigned char)s[i + 1]);
        if (negative || isdigit((unsigned char)s[i])) {
            size_t used;
            numbers.push_back(stoll(s.substr(i), &used));
            i += used;
        } else {
            i += 1;
        }
    }
    return numbers;
}

const int HALLWAY = 11;
const int ROOM_COLUMNS[4] = {2, 4, 6, 8};
const int STEP_ENERGY[4] = {1, 10, 100, 1000};

typedef pair<int, string> Burrow;  // energy, content

bool hallway_clear(const string& burrow, int start, int end) {
    // start itself is not checked, as the amphipod moving can be there
    int step = start < end ? 1 : -1;
    for (int i = start + step; i != end + step; i += step) {
        if (burrow[i] != '.') return false;
    }
    return true;
}

string swapped(string burrow, int first, int second) {
    swap(burrow[first], burrow[second]);
    return burrow;
}

// The burrow is the 11 hallway positions and then each room from top to bottom
vector<Burrow> next_moves(const string& burrow, int energy, int depth) {
    vector<Burrow> moves;

    // From the hallway into its room, only if the room has no strangers
    for (int position = 0; position < HALLWAY; position++) {
        char amphipod = burrow[position];
        if (amphipod == '.') continue;
        int room = amphipod - 'A';
        int room_start = HALLWAY + room * depth;
        string room_content = burrow.substr(room_start, depth);
        bool strangers = false;
        for (char c : room_content) {
            if (c != '.' && c != amphipod) strangers = true;
        }
        if (strangers || !hallway_clear(burrow, position, ROOM_COLUMNS[room])) continue;
        int spot = room_content.rfind('.');
        int steps = abs(position - ROOM_COLUMNS[room]) + spot + 1;
        moves.push_back({energy + steps * STEP_ENERGY[room], swapped(burrow, position, room_start + spot)});
    }

    // From the top of a room to the hallway, unless everybody there is already home
    for (int room = 0; room < 4; room++) {
        int room_start = HALLWAY + room * depth;
        string room_content = burrow.substr(room_start, depth);
        int occupants = 0;
        bool strangers = false;
        for (char c : room_content) {
            if (c != '.') occupants += 1;
            if (c != '.' && c != 'A' + room) strangers = true;
        }
        if (!strangers) continue;
        int top = depth - occupants;
        char amphipod = room_content[top];
        for (int position = 0; position < HALLWAY; position++) {
            bool above_room = position == 2 || position == 4 || position == 6 || position == 8;
            if (above_room || burrow[ROOM_COLUMNS[room]] != '.' || !hallway_clear(burrow, ROOM_COLUMNS[room], position)) continue;
            int steps = abs(position - ROOM_COLUMNS[room]) + top + 1;
            moves.push_back({energy + steps * STEP_ENERGY[amphipod - 'A'], swapped(burrow, room_start + top, position)});
        }
    }
    return moves;
}

// Dijkstra: always continue from the burrow that has spent the least energy so far
int least_energy(const vector<string>& rows) {
    int depth = rows.size();
    string start(HALLWAY, '.');
    string goal(HALLWAY, '.');
    for (int room = 0; room < 4; room++) {
        for (const string& row : rows) {
            start += row[3 + 2 * room];
            goal += (char)('A' + room);
        }
    }

    unordered_map<string, int> best_energy = {{start, 0}};
    priority_queue<Burrow, vector<Burrow>, greater<Burrow>> queue;
    queue.push({0, start});
    while (!queue.empty()) {
        auto [energy, burrow] = queue.top();
        queue.pop();
        if (burrow == goal) return energy;
        if (energy > best_energy[burrow]) continue;
        for (const auto& [next_energy, next_burrow] : next_moves(burrow, energy, depth)) {
            auto best = best_energy.find(next_burrow);
            if (best == best_energy.end() || next_energy < best->second) {
                best_energy[next_burrow] = next_energy;
                queue.push({next_energy, next_burrow});
            }
        }
    }
    return -1;
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    vector<string> rows;
    for (const string& line : file_content) {
        int letters = 0;
        for (char c : line) {
            if (c >= 'A' && c <= 'D') letters += 1;
        }
        if (letters == 4) rows.push_back(line);
    }

    int part_1_res = least_energy(rows);
    // The two folded lines of the diagram go between the two rows of the input
    int part_2_res = least_energy({rows[0], "  #D#C#B#A#", "  #D#B#A#C#", rows[1]});

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
