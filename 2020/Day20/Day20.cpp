#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

using namespace std;

typedef vector<string> Tile;

map<long long, Tile> tiles;
map<string, vector<long long>> tiles_with;  // the IDs of the tiles that have each border

// Top, right, bottom and left
vector<string> borders(const Tile& tile) {
    string right, left;
    for (const string& row : tile) {
        right += row.back();
        left += row[0];
    }
    return {tile[0], right, tile.back(), left};
}

// A flipped tile has its border reversed, so both ways count as the same border
string canonical(const string& border) {
    string reversed(border.rbegin(), border.rend());
    return min(border, reversed);
}

Tile rotate(const Tile& tile) {
    Tile res;
    for (size_t col = 0; col < tile[0].size(); col++) {
        string line;
        for (int row = tile.size() - 1; row >= 0; row--) line += tile[row][col];
        res.push_back(line);
    }
    return res;
}

// The four rotations of the tile, and the same flipped
vector<Tile> orientations(Tile tile) {
    vector<Tile> res;
    for (int i = 0; i < 4; i++) {
        tile = rotate(tile);
        res.push_back(tile);
        Tile flipped = tile;
        for (string& row : flipped) reverse(row.begin(), row.end());
        res.push_back(flipped);
    }
    return res;
}

bool is_outer(const string& border) {
    return tiles_with[canonical(border)].size() == 1;
}

// The other tile with that border, turned so its side (0 top, 3 left) is that border
pair<long long, Tile> neighbour(long long tile_id, const string& border, int side) {
    for (long long other : tiles_with[canonical(border)]) {
        if (other == tile_id) continue;
        for (const Tile& tile : orientations(tiles[other])) {
            if (borders(tile)[side] == border) return {other, tile};
        }
    }
    return {0, {}};
}

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    string line;
    long long current = 0;
    while (getline(file, line)) {
        if (line.empty()) continue;
        if (line[0] == 'T') current = stoll(line.substr(5, line.size() - 6));  // e.g. "Tile 2311:"
        else tiles[current].push_back(line);
    }

    for (auto& [tile_id, tile] : tiles) {
        for (const string& border : borders(tile)) tiles_with[canonical(border)].push_back(tile_id);
    }

    // The corners are the tiles with two borders that match nothing
    long long part_1_res = 1;
    vector<long long> corners;
    for (auto& [tile_id, tile] : tiles) {
        int outer = 0;
        for (const string& border : borders(tile)) outer += is_outer(border);
        if (outer == 2) {
            corners.push_back(tile_id);
            part_1_res *= tile_id;
        }
    }

    // Part 2: start at a corner turned to be the top left one, and go on from there
    int size = round(sqrt(tiles.size()));
    long long first_id = corners[0];
    Tile first_tile;
    for (const Tile& tile : orientations(tiles[first_id])) {
        if (is_outer(borders(tile)[0]) && is_outer(borders(tile)[3])) {
            first_tile = tile;
            break;
        }
    }

    Tile image;
    for (int tile_row = 0; tile_row < size; tile_row++) {
        vector<pair<long long, Tile>> row_tiles = {{first_id, first_tile}};
        for (int i = 0; i < size - 1; i++) {
            auto [tile_id, tile] = row_tiles.back();
            row_tiles.push_back(neighbour(tile_id, borders(tile)[1], 3));
        }
        if (tile_row < size - 1) {
            auto next = neighbour(first_id, borders(first_tile)[2], 0);
            first_id = next.first;
            first_tile = next.second;
        }

        // Without the borders of the tiles
        for (size_t row = 1; row + 1 < first_tile.size(); row++) {
            string image_line;
            for (auto& [tile_id, tile] : row_tiles) image_line += tile[row].substr(1, tile[row].size() - 2);
            image.push_back(image_line);
        }
    }

    const vector<string> MONSTER = {
        "                  # ",
        "#    ##    ##    ###",
        " #  #  #  #  #  #   ",
    };
    vector<pair<int, int>> monster_cells;
    for (size_t r = 0; r < MONSTER.size(); r++) {
        for (size_t c = 0; c < MONSTER[r].size(); c++) {
            if (MONSTER[r][c] == '#') monster_cells.push_back({r, c});
        }
    }

    // Only one orientation of the image has monsters
    int part_2_res = 0;
    for (const Tile& picture : orientations(image)) {
        set<pair<int, int>> found;
        for (size_t row = 0; row + MONSTER.size() <= picture.size(); row++) {
            for (size_t col = 0; col + MONSTER[0].size() <= picture[0].size(); col++) {
                bool is_monster = all_of(monster_cells.begin(), monster_cells.end(),
                                         [&](const pair<int, int>& cell) { return picture[row + cell.first][col + cell.second] == '#'; });
                if (is_monster) {
                    for (auto [r, c] : monster_cells) found.insert({row + r, col + c});
                }
            }
        }
        if (!found.empty()) {
            int total = 0;
            for (const string& row : picture) total += count(row.begin(), row.end(), '#');
            part_2_res = total - found.size();
        }
    }

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
