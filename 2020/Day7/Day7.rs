use std::collections::HashMap;
use std::env;
use std::fs;

type Rules = HashMap<String, Vec<(i64, String)>>;

fn contains_gold(colour: &str, rules: &Rules, memo: &mut HashMap<String, bool>) -> bool {
    if let Some(&res) = memo.get(colour) {
        return res;
    }
    let res = rules[colour]
        .iter()
        .any(|(_, inner)| inner == "shiny gold" || contains_gold(inner, rules, memo));
    memo.insert(colour.to_string(), res);
    res
}

fn bags_inside(colour: &str, rules: &Rules) -> i64 {
    rules[colour]
        .iter()
        .map(|(amount, inner)| amount * (1 + bags_inside(inner, rules)))
        .sum()
}

fn main() {
    let path = env::args().nth(1).unwrap();
    let file_content = fs::read_to_string(path).unwrap();

    // rules[colour] = list of (amount, inner colour)
    let mut rules: Rules = HashMap::new();
    for line in file_content.lines() {
        // e.g. "light red bags contain 1 bright white bag, 2 muted yellow bags."
        let (outer, inner) = line.trim_end_matches('.').split_once(" bags contain ").unwrap();
        let mut bags = Vec::new();
        if inner != "no other bags" {
            for bag in inner.split(", ") {
                let words: Vec<&str> = bag.split(' ').collect();
                bags.push((words[0].parse().unwrap(), format!("{} {}", words[1], words[2])));
            }
        }
        rules.insert(outer.to_string(), bags);
    }

    let mut memo = HashMap::new();
    let part_1_res = rules.keys().filter(|colour| contains_gold(colour, &rules, &mut memo)).count();
    let part_2_res = bags_inside("shiny gold", &rules);

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
