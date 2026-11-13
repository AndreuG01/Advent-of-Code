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
typedef tuple<int, int, int> Point;  // risk, row, column

// Dijkstra: always continue from the cheapest point reached so far
int lowest_risk(const Matrix& risk_matrix) {
    int num_rows = risk_matrix.size();
    int num_columns = risk_matrix[0].size();
    Matrix best_risk(num_rows, vector<int>(num_columns, INT32_MAX));
    best_risk[0][0] = 0;

    priority_queue<Point, vector<Point>, greater<Point>> queue;
    queue.push({0, 0, 0});
    int moves[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    while (!queue.empty()) {
        auto [risk, row, column] = queue.top();
        queue.pop();
        if (row == num_rows - 1 && column == num_columns - 1) return risk;
        if (risk > best_risk[row][column]) continue;
        for (auto& move : moves) {
            int i = row + move[0], j = column + move[1];
            if (i < 0 || i >= num_rows || j < 0 || j >= num_columns) continue;
            int new_risk = risk + risk_matrix[i][j];
            if (new_risk < best_risk[i][j]) {
                best_risk[i][j] = new_risk;
                queue.push({new_risk, i, j});
            }
        }
    }
    return -1;
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    int num_rows = file_content.size();
    int num_columns = file_content[0].size();
    Matrix risk_matrix(num_rows, vector<int>(num_columns));
    for (int i = 0; i < num_rows; i++) {
        for (int j = 0; j < num_columns; j++) risk_matrix[i][j] = file_content[i][j] - '0';
    }

    // The real cave is the map repeated 5 times in each direction, with risks going up by one each time
    Matrix full_matrix(num_rows * 5, vector<int>(num_columns * 5));
    for (int i = 0; i < num_rows * 5; i++) {
        for (int j = 0; j < num_columns * 5; j++) {
            int risk = risk_matrix[i % num_rows][j % num_columns] + i / num_rows + j / num_columns;
            full_matrix[i][j] = (risk - 1) % 9 + 1;  // 9 wraps back to 1
        }
    }

    int part_1_res = lowest_risk(risk_matrix);
    int part_2_res = lowest_risk(full_matrix);

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
