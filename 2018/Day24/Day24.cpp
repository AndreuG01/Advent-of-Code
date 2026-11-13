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

struct Group {
    string army;
    ll units, hp, damage, initiative;
    string damage_type;
    set<string> weak, immune;

    ll effective_power() const { return units * damage; }

    ll damage_to(const Group& other) const {
        if (other.immune.count(damage_type)) return 0;
        if (other.weak.count(damage_type)) return 2 * effective_power();
        return effective_power();
    }
};

string file_content;

set<string> trait_types(const string& text) {
    set<string> types;
    stringstream stream(text);
    string type;
    while (getline(stream, type, ',')) {
        size_t start = type.find_first_not_of(' ');
        types.insert(type.substr(start));
    }
    return types;
}

Group read_group(const string& army, const string& line) {
    Group group;
    group.army = army;
    vector<ll> numbers = numbers_in(line);
    group.units = numbers[0];
    group.hp = numbers[1];
    group.damage = numbers[2];
    group.initiative = numbers[3];

    size_t damage_end = line.find(" damage");
    size_t damage_start = line.rfind(' ', damage_end - 1) + 1;
    group.damage_type = line.substr(damage_start, damage_end - damage_start);

    size_t open = line.find('('), close = line.find(')');
    if (open != string::npos) {
        stringstream traits(line.substr(open + 1, close - open - 1));
        string trait;
        while (getline(traits, trait, ';')) {
            size_t start = trait.find_first_not_of(' ');
            trait = trait.substr(start);
            size_t to = trait.find(" to ");
            set<string> types = trait_types(trait.substr(to + 4));
            if (trait.substr(0, to) == "weak") {
                group.weak = types;
            } else {
                group.immune = types;
            }
        }
    }
    return group;
}

vector<Group> read_groups(ll boost) {
    vector<Group> groups;
    string army;
    stringstream text(file_content);
    string line;
    while (getline(text, line)) {
        if (line.empty()) continue;
        if (line.back() == ':') {
            army = line.substr(0, line.size() - 1);
            continue;
        }
        Group group = read_group(army, line);
        if (army == "Immune System") group.damage += boost;
        groups.push_back(group);
    }
    return groups;
}

// Returns (the winning army, empty if nobody can win, and its units left)
pair<string, ll> fight(ll boost) {
    vector<Group> groups = read_groups(boost);
    while (true) {
        set<string> armies;
        for (Group& group : groups) armies.insert(group.army);
        if (armies.size() < 2) break;

        // Target selection
        vector<int> order(groups.size());
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b) {
            return make_pair(-groups[a].effective_power(), -groups[a].initiative) < make_pair(-groups[b].effective_power(), -groups[b].initiative);
        });
        vector<int> targets(groups.size(), -1);
        set<int> chosen;
        for (int i : order) {
            Group& group = groups[i];
            int best = -1;
            tuple<ll, ll, ll> best_key;
            for (int j = 0; j < (int)groups.size(); j++) {
                Group& other = groups[j];
                if (other.army == group.army || chosen.count(j) || group.damage_to(other) <= 0) continue;
                tuple<ll, ll, ll> key = {group.damage_to(other), other.effective_power(), other.initiative};
                if (best < 0 || key > best_key) {
                    best = j;
                    best_key = key;
                }
            }
            if (best >= 0) {
                targets[i] = best;
                chosen.insert(best);
            }
        }

        // Attacking
        sort(order.begin(), order.end(), [&](int a, int b) { return groups[a].initiative > groups[b].initiative; });
        ll killed = 0;
        for (int i : order) {
            Group& group = groups[i];
            if (group.units > 0 && targets[i] >= 0) {
                Group& target = groups[targets[i]];
                ll losses = min(group.damage_to(target) / target.hp, target.units);
                target.units -= losses;
                killed += losses;
            }
        }

        // Neither side can hurt the other any more
        if (killed == 0) return {"", 0};
        groups.erase(remove_if(groups.begin(), groups.end(), [](const Group& group) { return group.units <= 0; }), groups.end());
    }

    ll units = 0;
    for (Group& group : groups) units += group.units;
    return {groups[0].army, units};
}

int main(int argc, char** argv) {
    file_content = read_text(argv[1]);

    ll part_1_res = fight(0).second;

    ll part_2_res = 0;
    for (ll boost = 1;; boost++) {
        auto [winner, units] = fight(boost);
        if (winner == "Immune System") {
            part_2_res = units;
            break;
        }
    }

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
