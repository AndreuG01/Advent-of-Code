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

// Reads a number of 1 to 3 digits at position i, moving i past it. Returns -1 if there is none.
int read_number(const string& text, size_t& i) {
    int digits = 0, value = 0;
    while (i < text.size() && isdigit((unsigned char)text[i]) && digits < 3) {
        value = value * 10 + (text[i] - '0');
        digits++;
        i++;
    }
    return digits > 0 ? value : -1;
}

int main(int argc, char** argv) {
    string file_content = read_text(argv[1]);

    ll part_1_res = 0;
    ll part_2_res = 0;
    bool do_operation = true;

    for (size_t start = 0; start < file_content.size(); start++) {
        if (file_content.compare(start, 4, "do()") == 0) {
            do_operation = true;
        } else if (file_content.compare(start, 7, "don't()") == 0) {
            do_operation = false;
        } else if (file_content.compare(start, 4, "mul(") == 0) {
            // mul(X,Y), where X and Y have 1 to 3 digits
            size_t i = start + 4;
            int num_1 = read_number(file_content, i);
            if (num_1 < 0 || i >= file_content.size() || file_content[i] != ',') continue;
            i++;
            int num_2 = read_number(file_content, i);
            if (num_2 < 0 || i >= file_content.size() || file_content[i] != ')') continue;
            part_1_res += num_1 * num_2;
            if (do_operation) part_2_res += num_1 * num_2;
        }
    }

    cout << "Part 1 res: " << part_1_res << '\n';
    cout << "Part 2 res: " << part_2_res << '\n';
}
