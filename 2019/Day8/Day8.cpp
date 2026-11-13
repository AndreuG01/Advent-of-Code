#include <algorithm>
#include <array>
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

const map<string, char> FONT = {
    {".##.#..##..######..##..#", 'A'}, {"###.#..####.#..##..####.", 'B'}, {".##.#..##...#...#..#.##.", 'C'},
    {"#####...###.#...#...####", 'E'}, {"#####...###.#...#...#...", 'F'}, {".##.#..##...#.###..#.###", 'G'},
    {"#..##..######..##..##..#", 'H'}, {".###..#...#...#...#..###", 'I'}, {"..##...#...#...##..#.##.", 'J'},
    {"#..##.#.##..#.#.#.#.#..#", 'K'}, {"#...#...#...#...#...####", 'L'}, {".##.#..##..##..##..#.##.", 'O'},
    {"###.#..##..####.#...#...", 'P'}, {"###.#..##..####.#.#.#..#", 'R'}, {".####...#....##....####.", 'S'},
    {"#..##..##..##..##..#.##.", 'U'}, {"#...#....#.#..#...#...#.", 'Y'}, {"####...#..#..#..#...####", 'Z'},
};

string read_letters(const vector<string>& image) {
    // Letters are 4 wide and 6 tall, with 1 empty column between them
    string letters;
    for (size_t start = 0; start < image[0].size(); start += 5) {
        string shape;
        for (const string& row : image) {
            for (size_t column = start; column < start + 4; column++) shape += column < row.size() ? row[column] : '.';
        }
        if (shape.find('#') == string::npos) continue;
        auto found = FONT.find(shape);
        letters += found == FONT.end() ? '?' : found->second;
    }
    return letters;
}

int main(int argc, char** argv) {
    string file_content = read_text(argv[1]);

    // The example image is 2x2, the real one 25x6
    size_t width = file_content.size() >= 150 ? 25 : 2;
    size_t height = file_content.size() >= 150 ? 6 : 2;
    size_t size = width * height;
    vector<string> layers;
    for (size_t i = 0; i < file_content.size(); i += size) layers.push_back(file_content.substr(i, size));

    string fewest_zeros = layers[0];
    for (const string& layer : layers) {
        if (count(layer.begin(), layer.end(), '0') < count(fewest_zeros.begin(), fewest_zeros.end(), '0')) fewest_zeros = layer;
    }
    int part_1_res = count(fewest_zeros.begin(), fewest_zeros.end(), '1') * count(fewest_zeros.begin(), fewest_zeros.end(), '2');

    // The first layer that isn't transparent (2) gives the colour of each pixel
    string pixels;
    for (size_t i = 0; i < size; i++) {
        for (const string& layer : layers) {
            if (layer[i] != '2') {
                pixels += layer[i] == '1' ? '#' : '.';
                break;
            }
        }
    }
    vector<string> image;
    for (size_t i = 0; i < size; i += width) image.push_back(pixels.substr(i, width));
    string part_2_res = height == 6 ? read_letters(image) : "0";

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
