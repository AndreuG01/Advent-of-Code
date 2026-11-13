#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <deque>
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

typedef pair<int, int> Point;

vector<Point> asteroids;

map<Point, vector<Point>> by_direction(Point station) {
    // Asteroids in the same direction hide each other: only the closest is visible
    map<Point, vector<Point>> directions;
    for (Point asteroid : asteroids) {
        if (asteroid == station) continue;
        int dx = asteroid.first - station.first;
        int dy = asteroid.second - station.second;
        int divisor = gcd(dx, dy);
        directions[{dx / divisor, dy / divisor}].push_back(asteroid);
    }
    return directions;
}

double clockwise_angle(Point direction) {
    // 0 is straight up, and y grows downwards
    double angle = atan2((double)direction.first, (double)-direction.second);
    return angle >= 0 ? angle : angle + 2 * M_PI;
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);
    for (size_t y = 0; y < file_content.size(); y++) {
        for (size_t x = 0; x < file_content[y].size(); x++) {
            if (file_content[y][x] == '#') asteroids.push_back({x, y});
        }
    }

    Point station = asteroids[0];
    size_t part_1_res = 0;
    for (Point asteroid : asteroids) {
        size_t visible = by_direction(asteroid).size();
        if (visible > part_1_res) {
            part_1_res = visible;
            station = asteroid;
        }
    }

    auto distance = [&](Point asteroid) {
        return abs(asteroid.first - station.first) + abs(asteroid.second - station.second);
    };

    // The n-th asteroid in a direction is vaporized on the n-th turn of the laser
    vector<tuple<int, double, Point>> vaporized;
    for (auto [direction, group] : by_direction(station)) {
        sort(group.begin(), group.end(), [&](Point a, Point b) { return distance(a) < distance(b); });
        for (size_t turn = 0; turn < group.size(); turn++) {
            vaporized.push_back({turn, clockwise_angle(direction), group[turn]});
        }
    }
    sort(vaporized.begin(), vaporized.end());

    int part_2_res = 0;
    if (vaporized.size() >= 200) {
        Point asteroid = get<2>(vaporized[199]);
        part_2_res = asteroid.first * 100 + asteroid.second;
    }

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
