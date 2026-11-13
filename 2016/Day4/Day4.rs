use std::collections::BTreeMap;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn checksum(name: &str) -> String {
    let mut counts = BTreeMap::new();
    for letter in name.chars().filter(|&letter| letter != '-') {
        *counts.entry(letter).or_insert(0) += 1;
    }
    let mut letters: Vec<(char, i32)> = counts.into_iter().collect();
    // Most common letters first, ties in alphabetical order
    letters.sort_by_key(|&(letter, count)| (-count, letter));
    letters.iter().take(5).map(|&(letter, _)| letter).collect()
}

fn decrypt(name: &str, sector: u32) -> String {
    name.chars()
        .map(|c| if c == '-' { ' ' } else { (((c as u32 - 'a' as u32 + sector) % 26) as u8 + b'a') as char })
        .collect()
}

fn main() {
    let file_content = read_text();

    let mut part_1_res = 0;
    let mut part_2_res = 0;

    for line in file_content.lines() {
        // e.g. "aaaaa-bbb-z-y-x-123[abxyz]"
        let (name, rest) = line.rsplit_once('-').unwrap();
        let (sector, expected) = rest.trim_end_matches(']').split_once('[').unwrap();
        let sector: u32 = sector.parse().unwrap();

        if checksum(name) == expected {
            part_1_res += sector;
            if decrypt(name, sector).contains("northpole") {
                part_2_res = sector;
            }
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
