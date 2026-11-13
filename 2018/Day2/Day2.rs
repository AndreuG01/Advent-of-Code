use std::collections::HashMap;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn common_letters(a: &str, b: &str) -> String {
    a.chars().zip(b.chars()).filter(|(x, y)| x == y).map(|(x, _)| x).collect()
}

fn main() {
    let file_content = read_text();
    let box_ids: Vec<&str> = file_content.lines().collect();

    let mut twos = 0;
    let mut threes = 0;
    for box_id in &box_ids {
        let mut counts = HashMap::new();
        for c in box_id.chars() {
            *counts.entry(c).or_insert(0) += 1;
        }
        twos += counts.values().any(|&count| count == 2) as i32;
        threes += counts.values().any(|&count| count == 3) as i32;
    }
    let part_1_res = twos * threes;

    // Two ids that differ in exactly one position
    let mut part_2_res = String::new();
    for i in 0..box_ids.len() {
        for j in i + 1..box_ids.len() {
            let common = common_letters(box_ids[i], box_ids[j]);
            if common.len() == box_ids[i].len() - 1 && part_2_res.is_empty() {
                part_2_res = common;
            }
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
