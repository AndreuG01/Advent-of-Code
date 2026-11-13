#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

using Mapping = array<long, 3>;  // destination start, source start, length
using Range = pair<long, long>;  // [start, end)

long seed_location(long seed, const vector<vector<Mapping>>& maps) {
    for (const auto& curr_map : maps) {
        for (const auto& [destination, source, length] : curr_map) {
            if (source <= seed && seed < source + length) {
                seed += destination - source;
                break;
            }
        }
    }
    return seed;
}

// Cut every range into the pieces each mapping moves. Whatever no mapping touches
// stays where it is
vector<Range> map_ranges(vector<Range> ranges, const vector<Mapping>& curr_map) {
    vector<Range> moved;
    for (const auto& [destination, source, length] : curr_map) {
        vector<Range> remaining;
        for (auto [start, end] : ranges) {
            long overlap_start = max(start, source);
            long overlap_end = min(end, source + length);
            if (overlap_start >= overlap_end) {
                remaining.push_back({start, end});
                continue;
            }
            moved.push_back({overlap_start + destination - source, overlap_end + destination - source});
            if (start < overlap_start) remaining.push_back({start, overlap_start});
            if (overlap_end < end) remaining.push_back({overlap_end, end});
        }
        ranges = remaining;
    }
    moved.insert(moved.end(), ranges.begin(), ranges.end());
    return moved;
}

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    string line;
    getline(file, line);

    vector<long> seeds;
    istringstream stream(line.substr(line.find(':') + 1));
    long num;
    while (stream >> num) seeds.push_back(num);

    vector<vector<Mapping>> maps;
    while (getline(file, line)) {
        if (line.empty()) continue;
        if (!isdigit(line[0])) {
            maps.push_back({});
            continue;
        }
        istringstream values(line);
        Mapping mapping;
        values >> mapping[0] >> mapping[1] >> mapping[2];
        maps.back().push_back(mapping);
    }

    long part_1_res = seed_location(seeds[0], maps);
    for (long seed : seeds) part_1_res = min(part_1_res, seed_location(seed, maps));

    // Part 2: the seeds line is made of (start, length) pairs
    vector<Range> ranges;
    for (size_t i = 0; i < seeds.size(); i += 2) ranges.push_back({seeds[i], seeds[i] + seeds[i + 1]});
    for (const auto& curr_map : maps) ranges = map_ranges(ranges, curr_map);

    long part_2_res = ranges[0].first;
    for (auto& [start, end] : ranges) part_2_res = min(part_2_res, start);

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
