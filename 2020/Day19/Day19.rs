use std::collections::{BTreeSet, HashMap};
use std::env;
use std::fs;

enum Rule {
    Letter(u8),
    Options(Vec<Vec<usize>>),
}

// Returns every position where the rule can end when it starts at pos
fn match_rule(rules: &HashMap<usize, Rule>, rule: usize, message: &[u8], pos: usize) -> BTreeSet<usize> {
    let mut ends = BTreeSet::new();
    if pos >= message.len() {
        return ends;
    }
    match &rules[&rule] {
        Rule::Letter(letter) => {
            if message[pos] == *letter {
                ends.insert(pos + 1);
            }
        }
        Rule::Options(options) => {
            for option in options {
                let mut positions = BTreeSet::from([pos]);
                for &sub_rule in option {
                    let mut new_positions = BTreeSet::new();
                    for &start in &positions {
                        new_positions.extend(match_rule(rules, sub_rule, message, start));
                    }
                    positions = new_positions;
                }
                ends.extend(positions);
            }
        }
    }
    ends
}

fn count_valid(rules: &HashMap<usize, Rule>, messages: &[&str]) -> usize {
    messages
        .iter()
        .filter(|message| match_rule(rules, 0, message.as_bytes(), 0).contains(&message.len()))
        .count()
}

fn main() {
    let path = env::args().nth(1).unwrap();
    let file_content = fs::read_to_string(path).unwrap();
    let (rules_block, messages_block) = file_content.trim().split_once("\n\n").unwrap();
    let messages: Vec<&str> = messages_block.lines().collect();

    let mut rules = HashMap::new();
    for line in rules_block.lines() {
        let (number, rule) = line.split_once(": ").unwrap();
        let number: usize = number.parse().unwrap();
        if rule.starts_with('"') {
            rules.insert(number, Rule::Letter(rule.as_bytes()[1]));
        } else {
            let options = rule
                .split(" | ")
                .map(|option| option.split(' ').map(|val| val.parse().unwrap()).collect())
                .collect();
            rules.insert(number, Rule::Options(options));
        }
    }

    let part_1_res = count_valid(&rules, &messages);

    // Part 2: the loops are fine, because every rule uses at least one letter
    // before going back to itself, so the matching always ends
    rules.insert(8, Rule::Options(vec![vec![42], vec![42, 8]]));
    rules.insert(11, Rule::Options(vec![vec![42, 31], vec![42, 11, 31]]));
    let part_2_res = count_valid(&rules, &messages);

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
