use std::collections::HashMap;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn score(pair_occurrences: &HashMap<String, u64>, last_letter: char) -> u64 {
    // Every letter is the first of a pair, except the last letter of the polymer, which never changes
    let mut letter_occurrences = HashMap::from([(last_letter, 1)]);
    for (pair, count) in pair_occurrences {
        *letter_occurrences.entry(pair.chars().next().unwrap()).or_insert(0) += count;
    }
    letter_occurrences.values().max().unwrap() - letter_occurrences.values().min().unwrap()
}

fn main() {
    let file_content = read_text();

    let (polymer_template, rules) = file_content.split_once("\n\n").unwrap();
    let intersection_rules: HashMap<&str, &str> = rules.lines().map(|line| line.split_once(" -> ").unwrap()).collect();
    let last_letter = polymer_template.chars().last().unwrap();

    // The polymer doubles each step, so only count how many times each pair appears
    let mut pair_occurrences: HashMap<String, u64> = HashMap::new();
    for j in 0..polymer_template.len() - 1 {
        *pair_occurrences.entry(polymer_template[j..j + 2].to_string()).or_insert(0) += 1;
    }

    let mut part_1_res = 0;
    for i in 0..40 {
        let mut new_occurrences = HashMap::new();
        for (pair, count) in &pair_occurrences {
            let inserted = intersection_rules[pair.as_str()];
            *new_occurrences.entry(format!("{}{}", &pair[0..1], inserted)).or_insert(0) += count;
            *new_occurrences.entry(format!("{}{}", inserted, &pair[1..2])).or_insert(0) += count;
        }
        pair_occurrences = new_occurrences;
        if i == 9 {
            part_1_res = score(&pair_occurrences, last_letter);
        }
    }

    let part_2_res = score(&pair_occurrences, last_letter);

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
