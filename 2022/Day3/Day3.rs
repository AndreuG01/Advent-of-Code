fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn priority(repeated: char) -> u32 {
    if repeated.is_ascii_lowercase() {
        repeated as u32 - 'a' as u32 + 1
    } else {
        repeated as u32 - 'A' as u32 + 1 + 26
    }
}

fn main() {
    let file_content = read_text();
    let lines: Vec<&str> = file_content.lines().collect();

    let mut part_1_res = 0;
    let mut part_2_res = 0;

    for s in &lines {
        let (c1, c2) = s.split_at(s.len() / 2);
        let repeated = c1.chars().find(|c| c2.contains(*c)).unwrap();
        part_1_res += priority(repeated);
    }

    for group in lines.chunks(3) {
        let repeated = group[0].chars().find(|c| group[1].contains(*c) && group[2].contains(*c)).unwrap();
        part_2_res += priority(repeated);
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
