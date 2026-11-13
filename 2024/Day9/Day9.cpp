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

// Free cells are -1, the rest hold the id of their file
ll checksum(const vector<int>& disk) {
    ll res = 0;
    for (size_t i = 0; i < disk.size(); i++) {
        if (disk[i] != -1) res += (ll)i * disk[i];
    }
    return res;
}

ll part_1(vector<int> disk) {
    size_t left = 0, right = disk.size() - 1;
    while (true) {
        while (left < disk.size() && disk[left] != -1) left++;
        while (right > 0 && disk[right] == -1) right--;
        if (left >= right) break;
        swap(disk[left], disk[right]);
    }
    return checksum(disk);
}

ll part_2(vector<int> disk, vector<array<int, 2>> slots_available, const vector<array<int, 2>>& nums_available) {
    for (int i = nums_available.size() - 1; i >= 0; i--) {
        array<int, 2> curr_num = nums_available[i];
        for (size_t j = 0; j < slots_available.size(); j++) {
            array<int, 2> curr_slot = slots_available[j];
            if (curr_slot[0] == 0 && curr_slot[1] == 0) continue;
            if (curr_num[0] <= curr_slot[0]) break;
            if (curr_num[1] <= curr_slot[1]) {
                int add_num = disk[curr_num[0]];
                for (int tmp = 0; tmp < curr_num[1]; tmp++) {
                    disk[curr_slot[0] + tmp] = add_num;
                    disk[curr_num[0] + tmp] = -1;
                }
                if (curr_num[1] == curr_slot[1]) {
                    slots_available[j] = {0, 0};
                } else {
                    slots_available[j][0] += curr_num[1];
                    slots_available[j][1] -= curr_num[1];
                    slots_available.push_back(curr_num);
                }
                break;
            }
        }
    }
    return checksum(disk);
}

int main(int argc, char** argv) {
    string file_content = read_text(argv[1]);

    vector<int> disk;
    vector<array<int, 2>> slots_available, nums_available;  // [start, length]
    for (size_t i = 0; i < file_content.size(); i++) {
        int length = file_content[i] - '0';
        if (length == 0) continue;
        int start = disk.size();
        if (i % 2 == 0) nums_available.push_back({start, length});
        else slots_available.push_back({start, length});
        for (int tmp = 0; tmp < length; tmp++) disk.push_back(i % 2 == 0 ? i / 2 : -1);
    }

    cout << "Part 1 res: " << part_1(disk) << '\n';
    cout << "Part 2 res: " << part_2(disk, slots_available, nums_available) << '\n';
}
