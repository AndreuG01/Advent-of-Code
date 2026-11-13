use std::collections::HashSet;
use std::env;
use std::fs;

fn main() {
    let path = env::args().nth(1).unwrap();
    let file_content = fs::read_to_string(path).unwrap();
    let entries: Vec<i64> = file_content.lines().map(|line| line.parse().unwrap()).collect();
    let seen: HashSet<i64> = entries.iter().copied().collect();

    let mut part_1_res = 0;
    let mut part_2_res = 0;

    // For each entry, the one that completes 2020 is known: just check if it exists
    for (i, &a) in entries.iter().enumerate() {
        if seen.contains(&(2020 - a)) {
            part_1_res = a * (2020 - a);
        }
        for &b in &entries[i + 1..] {
            if seen.contains(&(2020 - a - b)) {
                part_2_res = a * b * (2020 - a - b);
            }
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
