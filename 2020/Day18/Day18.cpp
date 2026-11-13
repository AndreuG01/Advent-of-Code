#include <fstream>
#include <iostream>
#include <string>
#include <utility>

using namespace std;

pair<long long, size_t> operand(const string& tokens, size_t pos, bool addition_first);

// Evaluates from pos to the closing parenthesis.
// Returns the value and the position after it.
// With addition_first, the sums are kept in value and multiplied at the end
pair<long long, size_t> evaluate(const string& tokens, size_t pos, bool addition_first) {
    long long product = 1;
    auto [value, next] = operand(tokens, pos, addition_first);
    pos = next;
    while (pos < tokens.size() && tokens[pos] != ')') {
        auto [right, next_pos] = operand(tokens, pos + 1, addition_first);
        if (tokens[pos] == '+') {
            value += right;
        } else if (addition_first) {
            product *= value;
            value = right;
        } else {
            value *= right;
        }
        pos = next_pos;
    }
    return {product * value, pos};
}

pair<long long, size_t> operand(const string& tokens, size_t pos, bool addition_first) {
    if (tokens[pos] == '(') {
        auto [value, next] = evaluate(tokens, pos + 1, addition_first);
        return {value, next + 1};  // skip the ")"
    }
    return {tokens[pos] - '0', pos + 1};
}

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    long long part_1_res = 0;
    long long part_2_res = 0;

    string line;
    while (getline(file, line)) {
        // All the numbers have one digit, so each character is a token
        string tokens;
        for (char c : line) {
            if (c != ' ') tokens += c;
        }
        if (tokens.empty()) continue;
        part_1_res += evaluate(tokens, 0, false).first;
        part_2_res += evaluate(tokens, 0, true).first;
    }

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
