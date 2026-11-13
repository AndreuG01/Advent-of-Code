#include <deque>
#include <fstream>
#include <iostream>
#include <set>
#include <string>
#include <utility>
#include <vector>

using namespace std;

typedef deque<int> Deck;

long long score(const Deck& deck) {
    long long res = 0;
    for (size_t i = 0; i < deck.size(); i++) res += (deck.size() - i) * deck[i];
    return res;
}

// Returns the winner and their deck
pair<int, Deck> recursive_combat(Deck deck_1, Deck deck_2) {
    set<pair<Deck, Deck>> seen;
    while (!deck_1.empty() && !deck_2.empty()) {
        if (!seen.insert({deck_1, deck_2}).second) return {1, deck_1};

        int card_1 = deck_1.front();
        int card_2 = deck_2.front();
        deck_1.pop_front();
        deck_2.pop_front();

        int winner;
        if ((int)deck_1.size() >= card_1 && (int)deck_2.size() >= card_2) {
            winner = recursive_combat(Deck(deck_1.begin(), deck_1.begin() + card_1),
                                      Deck(deck_2.begin(), deck_2.begin() + card_2)).first;
        } else {
            winner = card_1 > card_2 ? 1 : 2;
        }

        if (winner == 1) {
            deck_1.push_back(card_1);
            deck_1.push_back(card_2);
        } else {
            deck_2.push_back(card_2);
            deck_2.push_back(card_1);
        }
    }
    if (!deck_1.empty()) return {1, deck_1};
    return {2, deck_2};
}

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    Deck player_1, player_2;
    Deck* current = &player_1;
    string line;
    getline(file, line);  // Player 1:
    while (getline(file, line)) {
        if (line.empty()) continue;
        if (line[0] == 'P') current = &player_2;
        else current->push_back(stoi(line));
    }

    Deck deck_1 = player_1, deck_2 = player_2;
    while (!deck_1.empty() && !deck_2.empty()) {
        int card_1 = deck_1.front();
        int card_2 = deck_2.front();
        deck_1.pop_front();
        deck_2.pop_front();
        if (card_1 > card_2) {
            deck_1.push_back(card_1);
            deck_1.push_back(card_2);
        } else {
            deck_2.push_back(card_2);
            deck_2.push_back(card_1);
        }
    }
    long long part_1_res = score(deck_1.empty() ? deck_2 : deck_1);
    long long part_2_res = score(recursive_combat(player_1, player_2).second);

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}
