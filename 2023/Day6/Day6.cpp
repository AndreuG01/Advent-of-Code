#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

long compute_combinations(long time, long distance) {
    long combinations = 0;
    for (long j = 0; j <= time; j++) {
        if (j * (time - j) > distance) combinations++;
    }
    return combinations;
}

vector<string> values(const string& line) {
    istringstream stream(line);
    vector<string> res;
    string word;
    stream >> word;  // The "Time:" or "Distance:" label
    while (stream >> word) res.push_back(word);
    return res;
}

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    string time_line, distance_line;
    getline(file, time_line);
    getline(file, distance_line);

    vector<string> times = values(time_line);
    vector<string> distances = values(distance_line);

    long part1_res = 1;
    string time_part2, distance_part2;
    for (size_t i = 0; i < times.size(); i++) {
        part1_res *= compute_combinations(stol(times[i]), stol(distances[i]));
        time_part2 += times[i];
        distance_part2 += distances[i];
    }
    long part2_res = compute_combinations(stol(time_part2), stol(distance_part2));

    cout << "Part 1 res: " << part1_res << endl;
    cout << "Part 2 res: " << part2_res << endl;
}
