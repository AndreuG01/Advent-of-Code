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

typedef vector<vector<int>> Matrix;

const map<string, string> FONT = {
    {".##.#..##..######..##..#", "A"}, {"###.#..####.#..##..####.", "B"}, {".##.#..##...#...#..#.##.", "C"},
    {"#####...###.#...#...####", "E"}, {"#####...###.#...#...#...", "F"}, {".##.#..##...#.###..#.###", "G"},
    {"#..##..######..##..##..#", "H"}, {"..##...#...#...##..#.##.", "J"}, {"#..##.#.##..#.#.#.#.#..#", "K"},
    {"#...#...#...#...#...####", "L"}, {".##.#..##..##..##..#.##.", "O"}, {"###.#..##..####.#...#...", "P"},
    {"###.#..##..####.#.#.#..#", "R"}, {".####...#....##....####.", "S"}, {"#..##..##..##..##..#.##.", "U"},
    {"####...#..#..#..#...####", "Z"},
};

void fold_matrix(Matrix& matrix, char axis, int fold_coordinate) {
    int biggest_row = matrix.size();
    int biggest_column = matrix[0].size();
    if (axis == 'y') {
        // Horizontal fold
        int corresponding_row = fold_coordinate - 1;
        for (int row = fold_coordinate + 1; row < biggest_row; row++) {
            for (int column = 0; column < biggest_column; column++) {
                if (matrix[row][column] == 1) matrix[corresponding_row][column] = 1;
            }
            corresponding_row -= 1;
        }
        for (int row = fold_coordinate; row < biggest_row; row++) matrix[row].assign(biggest_column, 0);
    } else {
        // Vertical fold
        for (int row = 0; row < biggest_row; row++) {
            int corresponding_column = fold_coordinate - 1;
            for (int column = fold_coordinate + 1; column < biggest_column; column++) {
                if (matrix[row][column] == 1) matrix[row][corresponding_column] = 1;
                corresponding_column -= 1;
            }
            for (int column = fold_coordinate; column < biggest_column; column++) matrix[row][column] = 0;
        }
    }
}

int count_visible(const Matrix& matrix) {
    int visible = 0;
    for (const auto& row : matrix) visible += accumulate(row.begin(), row.end(), 0);
    return visible;
}

// The folded paper shows letters 4 wide and 6 tall, with 1 empty column between them
string read_letters(const Matrix& matrix) {
    string letters;
    for (size_t start = 0; start + 4 <= matrix[0].size(); start += 5) {
        string shape;
        for (int row = 0; row < 6; row++) {
            for (size_t column = start; column < start + 4; column++) shape += matrix[row][column] == 1 ? '#' : '.';
        }
        if (shape.find('#') != string::npos) {
            auto letter = FONT.find(shape);
            letters += letter != FONT.end() ? letter->second : "?";
        }
    }
    return letters;
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    // A white line separates the coordinates and the fold instructions
    size_t separator = find(file_content.begin(), file_content.end(), "") - file_content.begin();

    vector<pair<int, int>> all_points;
    int biggest_row = 0, biggest_column = 0;
    for (size_t i = 0; i < separator; i++) {
        vector<ll> coordinates = find_numbers(file_content[i]);
        all_points.push_back({coordinates[1], coordinates[0]});
        biggest_row = max(biggest_row, (int)coordinates[1]);
        biggest_column = max(biggest_column, (int)coordinates[0]);
    }

    Matrix matrix(biggest_row + 1, vector<int>(biggest_column + 1, 0));
    for (auto [row, column] : all_points) matrix[row][column] = 1;

    int part_1_res = 0;
    for (size_t i = separator + 1; i < file_content.size(); i++) {
        string instruction = file_content[i];
        size_t equals = instruction.find('=');
        fold_matrix(matrix, instruction[equals - 1], stoi(instruction.substr(equals + 1)));
        if (i == separator + 1) part_1_res = count_visible(matrix);
    }

    string part_2_res = read_letters(matrix);

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
