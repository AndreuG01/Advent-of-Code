#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    long long earliest;
    string schedule;
    file >> earliest >> schedule;

    // (position in the list, bus ID), ignoring the buses out of service
    vector<pair<long long, long long>> buses;
    stringstream stream(schedule);
    string bus;
    for (int i = 0; getline(stream, bus, ','); i++) {
        if (bus != "x") buses.push_back({i, stoll(bus)});
    }

    long long part_1_res = 0;
    long long part_2_res = 0;

    long long best_wait = -1;
    for (auto [position, id] : buses) {
        long long wait = (id - earliest % id) % id;
        if (best_wait == -1 || wait < best_wait) {
            best_wait = wait;
            part_1_res = id * wait;
        }
    }

    // Part 2: once a timestamp works for some buses, it works again every lcm of them
    // (the IDs are prime, so their product), so each new bus is found jumping by that step
    long long step = 1;
    for (auto [position, id] : buses) {
        while ((part_2_res + position) % id != 0) part_2_res += step;
        step *= id;
    }

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
