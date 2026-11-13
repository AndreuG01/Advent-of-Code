use std::collections::BTreeMap;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn main() {
    let file_content = read_text();

    let lines: Vec<Vec<char>> = file_content.lines().map(|line| line.chars().collect()).collect();

    let mut part_1_res = String::new();
    let mut part_2_res = String::new();

    for col in 0..lines[0].len() {
        let mut counts = BTreeMap::new();
        for line in &lines {
            *counts.entry(line[col]).or_insert(0) += 1;
        }
        part_1_res.push(*counts.iter().max_by_key(|entry| *entry.1).unwrap().0);
        part_2_res.push(*counts.iter().min_by_key(|entry| *entry.1).unwrap().0);
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
