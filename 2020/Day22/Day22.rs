use std::collections::{HashSet, VecDeque};
use std::env;
use std::fs;

type Deck = VecDeque<usize>;

fn score(deck: &Deck) -> usize {
    deck.iter().enumerate().map(|(i, card)| (deck.len() - i) * card).sum()
}

// Returns the winner and their deck
fn recursive_combat(mut deck_1: Deck, mut deck_2: Deck) -> (i32, Deck) {
    let mut seen = HashSet::new();
    while !deck_1.is_empty() && !deck_2.is_empty() {
        if !seen.insert((deck_1.clone(), deck_2.clone())) {
            return (1, deck_1);
        }

        let card_1 = deck_1.pop_front().unwrap();
        let card_2 = deck_2.pop_front().unwrap();

        let winner = if deck_1.len() >= card_1 && deck_2.len() >= card_2 {
            let sub_deck_1 = deck_1.iter().take(card_1).copied().collect();
            let sub_deck_2 = deck_2.iter().take(card_2).copied().collect();
            recursive_combat(sub_deck_1, sub_deck_2).0
        } else if card_1 > card_2 {
            1
        } else {
            2
        };

        if winner == 1 {
            deck_1.extend([card_1, card_2]);
        } else {
            deck_2.extend([card_2, card_1]);
        }
    }
    if deck_1.is_empty() { (2, deck_2) } else { (1, deck_1) }
}

fn main() {
    let path = env::args().nth(1).unwrap();
    let file_content = fs::read_to_string(path).unwrap();
    let players: Vec<Deck> = file_content
        .trim()
        .split("\n\n")
        .map(|block| block.lines().skip(1).map(|val| val.parse().unwrap()).collect())
        .collect();

    let mut deck_1 = players[0].clone();
    let mut deck_2 = players[1].clone();
    while !deck_1.is_empty() && !deck_2.is_empty() {
        let card_1 = deck_1.pop_front().unwrap();
        let card_2 = deck_2.pop_front().unwrap();
        if card_1 > card_2 {
            deck_1.extend([card_1, card_2]);
        } else {
            deck_2.extend([card_2, card_1]);
        }
    }
    let part_1_res = score(if deck_1.is_empty() { &deck_2 } else { &deck_1 });
    let part_2_res = score(&recursive_combat(players[0].clone(), players[1].clone()).1);

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
