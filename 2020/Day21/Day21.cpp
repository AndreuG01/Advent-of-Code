#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    vector<vector<string>> foods;
    // An allergen can only be in the ingredients that all its foods share
    map<string, set<string>> candidates;

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        // e.g. "mxmxvkd kfcds sqjhc nhms (contains dairy, fish)"
        stringstream stream(line);
        vector<string> ingredients;
        string word;
        while (stream >> word && word != "(contains") ingredients.push_back(word);
        foods.push_back(ingredients);

        set<string> food(ingredients.begin(), ingredients.end());
        while (stream >> word) {
            string allergen = word.substr(0, word.size() - 1);  // without the "," or ")"
            if (!candidates.count(allergen)) {
                candidates[allergen] = food;
                continue;
            }
            set<string> shared;
            for (const string& ingredient : candidates[allergen]) {
                if (food.count(ingredient)) shared.insert(ingredient);
            }
            candidates[allergen] = shared;
        }
    }

    set<string> dangerous;
    for (auto& [allergen, options] : candidates) dangerous.insert(options.begin(), options.end());

    int part_1_res = 0;
    for (auto& ingredients : foods) {
        for (const string& ingredient : ingredients) {
            if (!dangerous.count(ingredient)) part_1_res++;
        }
    }

    // Part 2: an allergen with only one ingredient left takes it from the others
    map<string, string> found;  // sorted by allergen
    while (found.size() < candidates.size()) {
        for (auto& [allergen, options] : candidates) {
            if (options.size() == 1) {
                string ingredient = *options.begin();
                found[allergen] = ingredient;
                for (auto& [other, other_options] : candidates) other_options.erase(ingredient);
            }
        }
    }

    string part_2_res;
    for (auto& [allergen, ingredient] : found) {
        if (!part_2_res.empty()) part_2_res += ",";
        part_2_res += ingredient;
    }

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
