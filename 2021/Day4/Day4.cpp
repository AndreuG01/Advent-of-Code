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

struct ElementBingo {
    int num;
    bool visited = false;
};

typedef vector<vector<ElementBingo>> Bingo;

vector<Bingo> read_bingos(const vector<string>& file_content) {
    vector<int> numbers;
    for (size_t i = 1; i < file_content.size(); i++) {
        stringstream line(file_content[i]);
        int number;
        while (line >> number) numbers.push_back(number);
    }
    vector<Bingo> bingos;
    for (size_t start = 0; start < numbers.size(); start += 25) {
        Bingo bingo(5);
        for (int i = 0; i < 25; i++) bingo[i / 5].push_back({numbers[start + i]});
        bingos.push_back(bingo);
    }
    return bingos;
}

bool bingo_wins(const Bingo& bingo) {
    for (int i = 0; i < 5; i++) {
        bool win_row = true, win_column = true;
        for (int j = 0; j < 5; j++) {
            win_row = win_row && bingo[i][j].visited;
            win_column = win_column && bingo[j][i].visited;
        }
        if (win_row || win_column) return true;
    }
    return false;
}

int get_winning_bingo(const vector<Bingo>& bingos) {
    for (size_t i = 0; i < bingos.size(); i++) {
        if (bingo_wins(bingos[i])) return i;
    }
    return -1;
}

void mark_number_visited(vector<Bingo>& bingos, int number) {
    for (Bingo& bingo : bingos) {
        for (auto& row : bingo) {
            for (ElementBingo& element : row) {
                if (element.num == number) element.visited = true;
            }
        }
    }
}

int get_score_bingo(const Bingo& bingo, int last_num_called) {
    int un_marked = 0;
    for (const auto& row : bingo) {
        for (const ElementBingo& element : row) {
            if (!element.visited) un_marked += element.num;
        }
    }
    return un_marked * last_num_called;
}

int main(int argc, char** argv) {
    vector<string> file_content = read_lines(argv[1]);

    vector<int> int_numbers;
    for (const string& number : split(file_content[0], ',')) int_numbers.push_back(stoi(number));

    int part_1_res = 0;
    int part_2_res = 0;

    // Part 1: the first bingo to win
    vector<Bingo> all_bingos = read_bingos(file_content);
    for (int number : int_numbers) {
        mark_number_visited(all_bingos, number);
        int winning_bingo = get_winning_bingo(all_bingos);
        if (winning_bingo != -1) {
            part_1_res = get_score_bingo(all_bingos[winning_bingo], number);
            break;
        }
    }

    // Part 2: the last bingo to win
    all_bingos = read_bingos(file_content);
    for (int number : int_numbers) {
        mark_number_visited(all_bingos, number);
        int winning_bingo = get_winning_bingo(all_bingos);
        // More than one bingo can win at the same time, so all the winning ones have to go
        while (winning_bingo != -1 && all_bingos.size() != 1) {
            all_bingos.erase(all_bingos.begin() + winning_bingo);
            winning_bingo = get_winning_bingo(all_bingos);
        }
        if (winning_bingo != -1 && all_bingos.size() == 1) {
            part_2_res = get_score_bingo(all_bingos[winning_bingo], number);
            break;
        }
    }

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
