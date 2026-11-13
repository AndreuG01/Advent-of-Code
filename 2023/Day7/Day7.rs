use std::cmp::Ordering;
use std::collections::HashMap;

const STRENGTH_PART1: &str = "23456789TJQKA";
const STRENGTH_PART2: &str = "J23456789TQKA";

fn occurences_hand(hand_str: &str) -> Vec<(char, u32)> {
    let mut hand_map: Vec<(char, u32)> = vec![];
    for letter in hand_str.chars() {
        match hand_map.iter_mut().find(|elem| elem.0 == letter) {
            Some(elem) => elem.1 += 1,
            None => hand_map.push((letter, 1)),
        }
    }

    // Sort letters based on their occurrences
    hand_map.sort_by(|a, b| b.1.cmp(&a.1));
    hand_map
}

fn assign_j(mut hand_map: Vec<(char, u32)>) -> Vec<(char, u32)> {
    let mut num_j = 0;
    for elem in hand_map.iter_mut() {
        if elem.0 == 'J' {
            num_j = elem.1;
            elem.1 -= num_j;
        }
    }

    if hand_map[0].0 == 'J' && hand_map.len() > 1 {
        hand_map[1].1 += num_j;
    } else {
        hand_map[0].1 += num_j;
    }
    hand_map
}

fn count_with(hand_map: &[(char, u32)], amount: u32) -> usize {
    hand_map.iter().filter(|elem| elem.1 == amount).count()
}

fn assign_score(hand_map: &[(char, u32)]) -> u32 {
    if count_with(hand_map, 5) > 0 {
        6 // Five of a kind
    } else if count_with(hand_map, 4) > 0 {
        5 // Four of a kind
    } else if count_with(hand_map, 3) > 0 && count_with(hand_map, 2) > 0 {
        4 // Full house
    } else if count_with(hand_map, 3) > 0 {
        3 // Three of a kind
    } else if count_with(hand_map, 2) == 2 {
        2 // Two pair
    } else if count_with(hand_map, 2) > 0 {
        1 // One pair
    } else {
        0 // High card
    }
}

// The strongest hand goes first
fn compare_hands(hand1: &(String, u32), hand2: &(String, u32), strength: &str) -> Ordering {
    if hand1.1 != hand2.1 {
        return hand2.1.cmp(&hand1.1);
    }
    for (a, b) in hand1.0.chars().zip(hand2.0.chars()) {
        if a != b {
            return strength.find(b).cmp(&strength.find(a));
        }
    }
    Ordering::Equal
}

fn main() {
    let path = std::env::args().nth(1).unwrap();
    let file_content = std::fs::read_to_string(path).unwrap();

    let mut hand_scores_part1 = vec![];
    let mut hand_scores_part2 = vec![];
    let mut bids: HashMap<String, u64> = HashMap::new();

    for line in file_content.lines() {
        let (hand, bid) = line.split_once(' ').unwrap();
        bids.insert(hand.to_string(), bid.parse().unwrap());
        hand_scores_part1.push((hand.to_string(), assign_score(&occurences_hand(hand))));
        hand_scores_part2.push((hand.to_string(), assign_score(&assign_j(occurences_hand(hand)))));
    }

    hand_scores_part1.sort_by(|a, b| compare_hands(a, b, STRENGTH_PART1));
    hand_scores_part2.sort_by(|a, b| compare_hands(a, b, STRENGTH_PART2));

    let total_cards = hand_scores_part1.len() as u64;
    let mut part1_res = 0;
    let mut part2_res = 0;
    for i in 0..hand_scores_part1.len() {
        part1_res += bids[&hand_scores_part1[i].0] * (total_cards - i as u64);
        part2_res += bids[&hand_scores_part2[i].0] * (total_cards - i as u64);
    }

    println!("Part 1 res: {}", part1_res);
    println!("Part 2 res: {}", part2_res);
}
