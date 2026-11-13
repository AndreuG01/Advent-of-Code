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

typedef vector<vector<bool>> Image;

int count_lit(const Image& image) {
    int lit = 0;
    for (const auto& row : image) lit += count(row.begin(), row.end(), true);
    return lit;
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    // The algorithm can be split over several lines, up to the first empty line
    size_t separator = find(file_content.begin(), file_content.end(), "") - file_content.begin();
    string algorithm;
    for (size_t i = 0; i < separator; i++) algorithm += file_content[i];

    Image image;
    for (size_t i = separator + 1; i < file_content.size(); i++) {
        vector<bool> row;
        for (char c : file_content[i]) row.push_back(c == '#');
        image.push_back(row);
    }

    // The infinite outside is all the same pixel, but it can change on every step
    bool outside = false;
    int part_1_res = 0;

    for (int step = 0; step < 50; step++) {
        int rows = image.size(), columns = image[0].size();
        Image enhanced(rows + 2, vector<bool>(columns + 2, false));
        for (int i = 0; i < rows + 2; i++) {
            for (int j = 0; j < columns + 2; j++) {
                int index = 0;
                for (int row = i - 2; row <= i; row++) {
                    for (int column = j - 2; column <= j; column++) {
                        bool inside = row >= 0 && row < rows && column >= 0 && column < columns;
                        bool pixel = inside ? image[row][column] : outside;
                        index = index * 2 + pixel;
                    }
                }
                enhanced[i][j] = algorithm[index] == '#';
            }
        }
        outside = algorithm[outside ? 511 : 0] == '#';
        image = enhanced;
        if (step == 1) part_1_res = count_lit(image);
    }

    int part_2_res = count_lit(image);

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
