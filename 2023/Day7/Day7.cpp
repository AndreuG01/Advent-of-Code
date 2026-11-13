#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

using namespace std;

const string strength_part1 = "23456789TJQKA";
const string strength_part2 = "J23456789TQKA";

using HandMap = vector<pair<char, int>>;
using Hand = pair<string, int>;

HandMap occurences_hand(const string& hand_str) {
    HandMap hand_map;
    for (char letter : hand_str) {
        auto found = find_if(hand_map.begin(), hand_map.end(), [&](auto& elem) { return elem.first == letter; });
        if (found == hand_map.end()) hand_map.push_back({letter, 1});
        else found->second++;
    }

    // Sort letters based on their occurrences
    stable_sort(hand_map.begin(), hand_map.end(), [](auto& a, auto& b) { return a.second > b.second; });
    return hand_map;
}

HandMap assign_j(HandMap hand_map) {
    int num_j = 0;
    for (auto& elem : hand_map) {
        if (elem.first == 'J') {
            num_j = elem.second;
            elem.second -= num_j;
        }
    }

    if (hand_map[0].first == 'J' && hand_map.size() > 1) hand_map[1].second += num_j;
    else hand_map[0].second += num_j;
    return hand_map;
}

int count_with(const HandMap& hand_map, int amount) {
    int res = 0;
    for (auto& elem : hand_map) {
        if (elem.second == amount) res++;
    }
    return res;
}

int assign_score(const HandMap& hand_map) {
    if (count_with(hand_map, 5)) return 6;  // Five of a kind
    if (count_with(hand_map, 4)) return 5;  // Four of a kind
    if (count_with(hand_map, 3) && count_with(hand_map, 2)) return 4;  // Full house
    if (count_with(hand_map, 3)) return 3;  // Three of a kind
    if (count_with(hand_map, 2) == 2) return 2;  // Two pair
    if (count_with(hand_map, 2)) return 1;  // One pair
    return 0;  // High card
}

// True if hand1 is stronger than hand2
bool stronger(const Hand& hand1, const Hand& hand2, const string& strength) {
    if (hand1.second != hand2.second) return hand1.second > hand2.second;
    for (size_t i = 0; i < hand1.first.size(); i++) {
        if (hand1.first[i] != hand2.first[i]) {
            return strength.find(hand1.first[i]) > strength.find(hand2.first[i]);
        }
    }
    return false;
}

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    vector<Hand> hand_scores_part1;
    vector<Hand> hand_scores_part2;
    map<string, long> bids;

    string hand;
    long bid;
    while (file >> hand >> bid) {
        bids[hand] = bid;
        hand_scores_part1.push_back({hand, assign_score(occurences_hand(hand))});
        hand_scores_part2.push_back({hand, assign_score(assign_j(occurences_hand(hand)))});
    }

    stable_sort(hand_scores_part1.begin(), hand_scores_part1.end(),
                [](const Hand& a, const Hand& b) { return stronger(a, b, strength_part1); });
    stable_sort(hand_scores_part2.begin(), hand_scores_part2.end(),
                [](const Hand& a, const Hand& b) { return stronger(a, b, strength_part2); });

    long total_cards = hand_scores_part1.size();
    long part1_res = 0;
    long part2_res = 0;
    for (long i = 0; i < total_cards; i++) {
        part1_res += bids[hand_scores_part1[i].first] * (total_cards - i);
        part2_res += bids[hand_scores_part2[i].first] * (total_cards - i);
    }

    cout << "Part 1 res: " << part1_res << endl;
    cout << "Part 2 res: " << part2_res << endl;
}
