#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

int get_hash(const string& input) {
    int res = 0;
    for (char character : input) {
        res += character;
        res *= 17;
        res %= 256;
    }
    return res;
}

long part_1(const vector<string>& input) {
    long res = 0;
    for (const string& text : input) res += get_hash(text);
    return res;
}

long part_2(const vector<string>& input) {
    vector<vector<pair<string, int>>> boxes(256);

    for (const string& text : input) {
        size_t equals = text.find('=');
        string box_str = text.substr(0, equals != string::npos ? equals : text.find('-'));
        auto& box = boxes[get_hash(box_str)];
        auto found = find_if(box.begin(), box.end(), [&](auto& elem) { return elem.first == box_str; });

        if (equals != string::npos) {
            int focal_length = stoi(text.substr(equals + 1));
            if (found != box.end()) found->second = focal_length;
            else box.push_back({box_str, focal_length});
        } else if (found != box.end()) {
            box.erase(found);
        }
    }

    long res = 0;
    for (size_t key = 0; key < boxes.size(); key++) {
        for (size_t pos = 0; pos < boxes[key].size(); pos++) {
            res += (key + 1) * (pos + 1) * boxes[key][pos].second;
        }
    }
    return res;
}

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    string file_content;
    getline(file, file_content);

    vector<string> strings;
    istringstream stream(file_content);
    string text;
    while (getline(stream, text, ',')) strings.push_back(text);

    cout << "Part 1 res: " << part_1(strings) << endl;
    cout << "Part 2 res: " << part_2(strings) << endl;
}
