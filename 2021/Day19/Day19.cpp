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

typedef array<int, 3> Beacon;
typedef vector<Beacon> Beacons;
typedef array<int, 6> Rotation;  // axis for x, y and z, then the sign for x, y and z

vector<Rotation> all_rotations() {
    vector<Rotation> rotations;
    int orders[6][3] = {{0, 1, 2}, {1, 2, 0}, {2, 0, 1}, {0, 2, 1}, {2, 1, 0}, {1, 0, 2}};
    for (int i = 0; i < 6; i++) {
        int order_sign = i < 3 ? 1 : -1;  // the last 3 orders swap two axes, which mirrors the space
        for (int sign_x : {1, -1}) {
            for (int sign_y : {1, -1}) {
                for (int sign_z : {1, -1}) {
                    if (order_sign * sign_x * sign_y * sign_z == 1) {  // skip the mirrored ones
                        rotations.push_back({orders[i][0], orders[i][1], orders[i][2], sign_x, sign_y, sign_z});
                    }
                }
            }
        }
    }
    return rotations;
}

Beacons rotate_beacons(const Beacons& beacons, const Rotation& rotation) {
    Beacons rotated;
    for (const Beacon& beacon : beacons) {
        rotated.push_back({beacon[rotation[0]] * rotation[3], beacon[rotation[1]] * rotation[4], beacon[rotation[2]] * rotation[5]});
    }
    return rotated;
}

// If 12 beacons match, gives the position of the second scanner seen from the first one
bool find_offset(const Beacons& known, const Beacons& rotated, Beacon& offset) {
    map<Beacon, int> offsets;
    for (const Beacon& first : known) {
        for (const Beacon& second : rotated) {
            Beacon candidate = {first[0] - second[0], first[1] - second[1], first[2] - second[2]};
            offsets[candidate] += 1;
            if (offsets[candidate] >= 12) {
                offset = candidate;
                return true;
            }
        }
    }
    return false;
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    vector<Beacons> scanners;
    for (const string& line : file_content) {
        if (line.rfind("---", 0) == 0) {
            scanners.push_back({});
        } else if (!line.empty()) {
            vector<ll> coordinates = find_numbers(line);
            scanners.back().push_back({(int)coordinates[0], (int)coordinates[1], (int)coordinates[2]});
        }
    }

    vector<Rotation> rotations = all_rotations();

    // Put every scanner in the coordinates of scanner 0
    vector<Beacon> positions = {{0, 0, 0}};
    vector<Beacons> aligned = {scanners[0]};
    vector<Beacons> pending(scanners.begin() + 1, scanners.end());

    for (size_t current = 0; current < aligned.size(); current++) {
        for (size_t i = 0; i < pending.size();) {
            bool found = false;
            for (const Rotation& rotation : rotations) {
                Beacons rotated = rotate_beacons(pending[i], rotation);
                Beacon offset;
                if (find_offset(aligned[current], rotated, offset)) {
                    for (Beacon& beacon : rotated) {
                        for (int axis = 0; axis < 3; axis++) beacon[axis] += offset[axis];
                    }
                    aligned.push_back(rotated);
                    positions.push_back(offset);
                    found = true;
                    break;
                }
            }
            if (found) pending.erase(pending.begin() + i);
            else i += 1;
        }
    }

    set<Beacon> all_beacons;
    for (const Beacons& beacons : aligned) all_beacons.insert(beacons.begin(), beacons.end());
    size_t part_1_res = all_beacons.size();

    int part_2_res = 0;
    for (const Beacon& first : positions) {
        for (const Beacon& second : positions) {
            part_2_res = max(part_2_res, abs(first[0] - second[0]) + abs(first[1] - second[1]) + abs(first[2] - second[2]));
        }
    }

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
