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

// Positions are (row, column), so comparing them is comparing in reading order
typedef pair<int, int> Pos;
const Pos ADJACENT[4] = {{-1, 0}, {0, -1}, {0, 1}, {1, 0}};  // also in reading order

vector<string> lines;

vector<Pos> neighbours(Pos pos) {
    vector<Pos> result;
    for (auto [dr, dc] : ADJACENT) result.push_back({pos.first + dr, pos.second + dc});
    return result;
}

struct Unit {
    char kind;
    Pos pos;
    int attack;
    int hp = 200;
};

map<Pos, int> distances_from(Pos start, const set<Pos>& blocked) {
    map<Pos, int> distances = {{start, 0}};
    deque<Pos> queue = {start};
    while (!queue.empty()) {
        Pos curr = queue.front();
        queue.pop_front();
        for (Pos pos : neighbours(curr)) {
            if (!blocked.count(pos) && !distances.count(pos)) {
                distances[pos] = distances[curr] + 1;
                queue.push_back(pos);
            }
        }
    }
    return distances;
}

bool is_adjacent(Pos a, Pos b) {
    return abs(a.first - b.first) + abs(a.second - b.second) == 1;
}

void move_unit(Unit& unit, const vector<Unit*>& enemies, const set<Pos>& walls, set<Pos>& occupied) {
    for (Unit* enemy : enemies) {
        if (is_adjacent(enemy->pos, unit.pos)) return;
    }

    set<Pos> blocked = walls;
    blocked.insert(occupied.begin(), occupied.end());

    map<Pos, int> distances = distances_from(unit.pos, blocked);

    // Nearest square, the first in reading order if tied
    bool found = false;
    pair<int, Pos> chosen;
    for (Unit* enemy : enemies) {
        for (Pos pos : neighbours(enemy->pos)) {
            if (blocked.count(pos) || !distances.count(pos)) continue;
            pair<int, Pos> option = {distances[pos], pos};
            if (!found || option < chosen) chosen = option;
            found = true;
        }
    }
    if (!found) return;

    // The first step in reading order among those on a shortest path
    map<Pos, int> back = distances_from(chosen.second, blocked);
    bool has_step = false;
    pair<int, Pos> step;
    for (Pos pos : neighbours(unit.pos)) {
        if (!back.count(pos)) continue;
        pair<int, Pos> option = {back[pos], pos};
        if (!has_step || option < step) step = option;
        has_step = true;
    }

    occupied.erase(unit.pos);
    occupied.insert(step.second);
    unit.pos = step.second;
}

// Returns (outcome, whether any elf died)
pair<int, bool> battle(int elf_attack) {
    set<Pos> walls;
    vector<Unit> units;
    for (int r = 0; r < (int)lines.size(); r++) {
        for (int c = 0; c < (int)lines[r].size(); c++) {
            char cell = lines[r][c];
            if (cell == '#') walls.insert({r, c});
            if (cell == 'E') units.push_back({'E', {r, c}, elf_attack});
            if (cell == 'G') units.push_back({'G', {r, c}, 3});
        }
    }
    int num_elves = count_if(units.begin(), units.end(), [](const Unit& unit) { return unit.kind == 'E'; });

    int rounds = 0;
    while (true) {
        sort(units.begin(), units.end(), [](const Unit& a, const Unit& b) { return a.pos < b.pos; });
        set<Pos> occupied;
        for (Unit& unit : units) occupied.insert(unit.pos);

        for (Unit& unit : units) {
            if (unit.hp <= 0) continue;

            vector<Unit*> enemies;
            for (Unit& other : units) {
                if (other.kind != unit.kind && other.hp > 0) enemies.push_back(&other);
            }
            if (enemies.empty()) {
                int hp = 0, elves = 0;
                for (Unit& other : units) {
                    if (other.hp > 0) {
                        hp += other.hp;
                        elves += other.kind == 'E';
                    }
                }
                return {rounds * hp, elves < num_elves};
            }

            move_unit(unit, enemies, walls, occupied);

            Unit* target = nullptr;
            for (Unit* enemy : enemies) {
                if (!is_adjacent(enemy->pos, unit.pos)) continue;
                if (!target || make_pair(enemy->hp, enemy->pos) < make_pair(target->hp, target->pos)) target = enemy;
            }
            if (target) {
                target->hp -= unit.attack;
                if (target->hp <= 0) occupied.erase(target->pos);
            }
        }

        units.erase(remove_if(units.begin(), units.end(), [](const Unit& unit) { return unit.hp <= 0; }), units.end());
        rounds++;
    }
}

int main(int argc, char** argv) {
    lines = read_lines(argv[1]);

    int part_1_res = battle(3).first;

    // The lowest attack power that lets the elves win without losses
    int part_2_res = 0;
    for (int elf_attack = 4;; elf_attack++) {
        auto [outcome, elf_died] = battle(elf_attack);
        if (!elf_died) {
            part_2_res = outcome;
            break;
        }
    }

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
