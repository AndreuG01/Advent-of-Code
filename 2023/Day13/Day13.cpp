#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

using Pattern = vector<string>;

Pattern transpose(const Pattern& pattern) {
    Pattern transposed_pattern(pattern[0].size(), string(pattern.size(), ' '));
    for (size_t i = 0; i < pattern.size(); i++) {
        for (size_t j = 0; j < pattern[0].size(); j++) transposed_pattern[j][i] = pattern[i][j];
    }
    return transposed_pattern;
}

bool vertical_reflection(const Pattern& pattern, int col) {
    int num_cols = pattern[0].size();
    for (const string& row : pattern) {
        for (int j = 0; j < num_cols; j++) {
            int sym_col = col * 2 + 1 - j;
            if (0 <= sym_col && sym_col < num_cols && row[j] != row[sym_col]) return false;
        }
    }
    return true;
}

// {vertical, horizontal} reflection lines, -1 when there is none
struct Reflection {
    int vert = -1;
    int hor = -1;
};

Reflection process_pattern(const Pattern& pattern, Reflection avoid = {}) {
    Reflection res;
    for (int col = 0; col + 1 < (int)pattern[0].size(); col++) {
        if (col != avoid.vert && vertical_reflection(pattern, col)) {
            res.vert = col;
            break;
        }
    }

    Pattern transposed_pattern = transpose(pattern);
    for (int row = 0; row + 1 < (int)pattern.size(); row++) {
        if (row != avoid.hor && vertical_reflection(transposed_pattern, row)) {
            res.hor = row;
            break;
        }
    }
    return res;
}

long compute_score(Reflection pat) {
    return pat.vert != -1 ? pat.vert + 1 : (pat.hor + 1) * 100;
}

long process_pattern2(const Pattern& pattern) {
    Reflection pat = process_pattern(pattern);

    for (size_t i = 0; i < pattern.size(); i++) {
        for (size_t j = 0; j < pattern[0].size(); j++) {
            Pattern copy_pat = pattern;
            copy_pat[i][j] = pattern[i][j] == '.' ? '#' : '.';

            Reflection pat2 = process_pattern(copy_pat, pat);
            if (pat2.vert != -1 || pat2.hor != -1) return compute_score(pat2);
        }
    }
    return 0;
}

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    long part1_res = 0;
    long part2_res = 0;

    Pattern pattern;
    string line;
    while (getline(file, line)) {
        if (!line.empty()) {
            pattern.push_back(line);
            continue;
        }
        part1_res += compute_score(process_pattern(pattern));
        part2_res += process_pattern2(pattern);
        pattern.clear();
    }

    // Check last pattern
    if (!pattern.empty()) {
        part1_res += compute_score(process_pattern(pattern));
        part2_res += process_pattern2(pattern);
    }

    cout << "Part 1 res: " << part1_res << endl;
    cout << "Part 2 res: " << part2_res << endl;
}
