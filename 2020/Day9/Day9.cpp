#include <algorithm>
#include <fstream>
#include <iostream>
#include <set>
#include <vector>

using namespace std;

bool is_sum_of_two(long long target, const vector<long long>& numbers, size_t start, size_t end) {
    set<long long> seen(numbers.begin() + start, numbers.begin() + end);
    for (size_t i = start; i < end; i++) {
        long long other = target - numbers[i];
        if (other != numbers[i] && seen.count(other)) return true;
    }
    return false;
}

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    vector<long long> numbers;
    long long value;
    while (file >> value) numbers.push_back(value);
    size_t preamble = numbers.size() < 100 ? 5 : 25;  // the example uses a shorter preamble

    long long part_1_res = 0;
    long long part_2_res = 0;

    for (size_t i = preamble; i < numbers.size(); i++) {
        if (!is_sum_of_two(numbers[i], numbers, i - preamble, i)) {
            part_1_res = numbers[i];
            break;
        }
    }

    // Part 2: all numbers are positive, so a window that grows on the right
    // when the sum is short and shrinks on the left when it is too big finds the range
    size_t start = 0;
    long long total = 0;
    for (size_t end = 0; end < numbers.size(); end++) {
        total += numbers[end];
        while (total > part_1_res) {
            total -= numbers[start];
            start++;
        }
        if (total == part_1_res && end > start) {
            auto [low, high] = minmax_element(numbers.begin() + start, numbers.begin() + end + 1);
            part_2_res = *low + *high;
            break;
        }
    }

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
