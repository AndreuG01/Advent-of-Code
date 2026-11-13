#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

long long mask_value(const string& mask, char x_becomes) {
    long long res = 0;
    for (char c : mask) res = res * 2 + ((c == 'X' ? x_becomes : c) - '0');
    return res;
}

vector<long long> floating_addresses(long long address, const string& mask) {
    // The 1s of the mask set bits and each X doubles the addresses
    vector<long long> addresses = {address | mask_value(mask, '0')};
    for (size_t i = 0; i < mask.size(); i++) {
        if (mask[i] != 'X') continue;
        long long bit = 1LL << (mask.size() - 1 - i);
        size_t count = addresses.size();
        for (size_t j = 0; j < count; j++) {
            addresses.push_back(addresses[j] | bit);
            addresses[j] &= ~bit;
        }
    }
    return addresses;
}

long long total(const unordered_map<long long, long long>& memory) {
    long long res = 0;
    for (auto& [address, value] : memory) res += value;
    return res;
}

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    unordered_map<long long, long long> memory;
    unordered_map<long long, long long> memory_2;
    string mask;

    string left, equals, right;
    while (file >> left >> equals >> right) {
        if (left == "mask") {
            mask = right;
            continue;
        }
        long long address = stoll(left.substr(4, left.size() - 5));
        long long value = stoll(right);
        // The 1s of the mask set bits, the 0s clear them
        memory[address] = (value | mask_value(mask, '0')) & mask_value(mask, '1');
        // Part 2: the mask now changes where the values go
        for (long long floating : floating_addresses(address, mask)) memory_2[floating] = value;
    }

    cout << "Part 1 res: " << total(memory) << endl;
    cout << "Part 2 res: " << total(memory_2) << endl;
}
