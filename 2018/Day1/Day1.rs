use std::collections::HashSet;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

// Every integer in a line, with its sign when it has one
fn numbers_in(line: &str) -> Vec<i64> {
    let chars: Vec<char> = line.chars().collect();
    let mut numbers = vec![];
    let mut i = 0;
    while i < chars.len() {
        let negative = chars[i] == '-' && i + 1 < chars.len() && chars[i + 1].is_ascii_digit();
        if chars[i].is_ascii_digit() || negative {
            let mut end = i + negative as usize;
            let mut value = 0i64;
            while end < chars.len() && chars[end].is_ascii_digit() {
                value = value * 10 + chars[end].to_digit(10).unwrap() as i64;
                end += 1;
            }
            numbers.push(if negative { -value } else { value });
            i = end;
        } else {
            i += 1;
        }
    }
    numbers
}

fn main() {
    let file_content = read_text();
    let changes: Vec<i64> = file_content.lines().map(|line| numbers_in(line)[0]).collect();

    let part_1_res: i64 = changes.iter().sum();

    // Keep going through the list until a frequency appears for the second time
    let mut part_2_res = 0;
    let mut frequency = 0;
    let mut seen = HashSet::from([0]);
    let mut found = false;
    while !found {
        for change in &changes {
            frequency += change;
            if !seen.insert(frequency) {
                part_2_res = frequency;
                found = true;
                break;
            }
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
