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

struct Particle {
    array<ll, 3> position, velocity, acceleration;
};

ll manhattan(const array<ll, 3>& vector) {
    return abs(vector[0]) + abs(vector[1]) + abs(vector[2]);
}

// After t ticks a position is p + v * t + a * t * (t + 1) / 2, so jump far ahead
// and compare distances. Comparing |a| alone is not enough: particles can tie.
ll distance_after(const Particle& particle, ll ticks) {
    array<ll, 3> position;
    for (int i = 0; i < 3; i++) {
        position[i] = particle.position[i] + particle.velocity[i] * ticks +
                      particle.acceleration[i] * ticks * (ticks + 1) / 2;
    }
    return manhattan(position);
}

int main(int argc, char** argv) {
    vector<Particle> particles;
    regex number("-?\\d+");
    for (const string& line : read_lines(argv[1])) {
        // e.g. "p=< 3,0,0>, v=< 2,0,0>, a=<-1,0,0>"
        vector<ll> values;
        for (sregex_iterator it(line.begin(), line.end(), number), end; it != end; ++it) {
            values.push_back(stoll(it->str()));
        }
        particles.push_back({{values[0], values[1], values[2]},
                             {values[3], values[4], values[5]},
                             {values[6], values[7], values[8]}});
    }

    int part_1_res = 0;
    for (size_t i = 1; i < particles.size(); i++) {
        if (distance_after(particles[i], 1000000) < distance_after(particles[part_1_res], 1000000)) {
            part_1_res = i;
        }
    }

    // Part 2: tick until collisions are long over
    vector<Particle> alive = particles;
    for (int tick = 0; tick < 1000; tick++) {
        map<array<ll, 3>, int> places;
        for (Particle& particle : alive) {
            for (int i = 0; i < 3; i++) {
                particle.velocity[i] += particle.acceleration[i];
                particle.position[i] += particle.velocity[i];
            }
            places[particle.position]++;
        }
        vector<Particle> survivors;
        for (const Particle& particle : alive) {
            if (places[particle.position] == 1) survivors.push_back(particle);
        }
        alive = survivors;
    }
    int part_2_res = alive.size();

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
