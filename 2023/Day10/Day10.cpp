#include <cstdlib>
#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

using namespace std;

using Pos = pair<int, int>;

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    vector<string> file_content;
    string line;
    while (getline(file, line)) {
        if (!line.empty()) file_content.push_back(line);
    }

    int num_rows = file_content.size();
    int num_cols = file_content[0].size();

    // The (row, column) movements of each pipe
    map<char, vector<Pos>> pipes = {
        {'|', {{-1, 0}, {1, 0}}},
        {'-', {{0, -1}, {0, 1}}},
        {'L', {{-1, 0}, {0, 1}}},
        {'J', {{-1, 0}, {0, -1}}},
        {'7', {{1, 0}, {0, -1}}},
        {'F', {{1, 0}, {0, 1}}},
    };

    Pos start;
    for (int i = 0; i < num_rows; i++) {
        size_t found = file_content[i].find('S');
        if (found != string::npos) start = {i, (int)found};
    }

    // A neighbour is part of the loop if one of its ends points back to S
    Pos direction;
    for (Pos candidate : vector<Pos>{{-1, 0}, {1, 0}, {0, -1}, {0, 1}}) {
        int row = start.first + candidate.first;
        int col = start.second + candidate.second;
        if (row < 0 || row >= num_rows || col < 0 || col >= num_cols) continue;
        bool connected = false;
        for (Pos end : pipes[file_content[row][col]]) {
            if (end == Pos{-candidate.first, -candidate.second}) connected = true;
        }
        if (connected) {
            direction = candidate;
            break;
        }
    }

    // Walk the loop until we are back at S
    vector<Pos> loop = {start};
    Pos pos = {start.first + direction.first, start.second + direction.second};
    while (pos != start) {
        loop.push_back(pos);
        const vector<Pos>& ends = pipes[file_content[pos.first][pos.second]];
        // Leave through the end we did not come from
        Pos came_from = {-direction.first, -direction.second};
        direction = ends[0] == came_from ? ends[1] : ends[0];
        pos = {pos.first + direction.first, pos.second + direction.second};
    }

    long part_1_res = loop.size() / 2;

    // Shoelace formula for the area of the loop, and Pick's theorem to go from the
    // area to the number of tiles inside it
    long area = 0;
    for (size_t i = 0; i < loop.size(); i++) {
        Pos a = loop[i];
        Pos b = loop[(i + 1) % loop.size()];
        area += (long)a.first * b.second - (long)b.first * a.second;
    }
    long part_2_res = labs(area) / 2 - (long)loop.size() / 2 + 1;

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
