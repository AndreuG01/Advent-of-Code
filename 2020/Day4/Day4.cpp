#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

const vector<string> REQUIRED = {"byr", "iyr", "eyr", "hgt", "hcl", "ecl", "pid"};
const vector<string> EYE_COLOURS = {"amb", "blu", "brn", "gry", "grn", "hzl", "oth"};

bool is_digits(const string& value) {
    return !value.empty() && all_of(value.begin(), value.end(), [](char c) { return isdigit(c); });
}

bool valid_year(const string& value, int low, int high) {
    return value.size() == 4 && is_digits(value) && low <= stoi(value) && stoi(value) <= high;
}

bool valid_height(const string& value) {
    if (value.size() < 3) return false;
    string number = value.substr(0, value.size() - 2);
    string unit = value.substr(value.size() - 2);
    if (!is_digits(number)) return false;
    if (unit == "cm") return 150 <= stoi(number) && stoi(number) <= 193;
    if (unit == "in") return 59 <= stoi(number) && stoi(number) <= 76;
    return false;
}

bool valid_hair(const string& hair) {
    if (hair.size() != 7 || hair[0] != '#') return false;
    return all_of(hair.begin() + 1, hair.end(), [](char c) { return string("0123456789abcdef").find(c) != string::npos; });
}

bool valid_values(map<string, string>& passport) {
    return valid_year(passport["byr"], 1920, 2002)
        && valid_year(passport["iyr"], 2010, 2020)
        && valid_year(passport["eyr"], 2020, 2030)
        && valid_height(passport["hgt"])
        && valid_hair(passport["hcl"])
        && find(EYE_COLOURS.begin(), EYE_COLOURS.end(), passport["ecl"]) != EYE_COLOURS.end()
        && passport["pid"].size() == 9 && is_digits(passport["pid"]);
}

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    int part_1_res = 0;
    int part_2_res = 0;

    map<string, string> passport;
    auto check = [&]() {
        bool complete = all_of(REQUIRED.begin(), REQUIRED.end(), [&](const string& key) { return passport.count(key) > 0; });
        if (complete) {
            part_1_res++;
            if (valid_values(passport)) part_2_res++;
        }
        passport.clear();
    };

    string line;
    while (getline(file, line)) {
        if (line.empty()) {
            check();
            continue;
        }
        stringstream stream(line);
        string field;
        while (stream >> field) {
            size_t colon = field.find(':');
            passport[field.substr(0, colon)] = field.substr(colon + 1);
        }
    }
    check();

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
