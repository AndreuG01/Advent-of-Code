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

fn next_value(start: i64, seed: i64, multiplier: i64) -> i64 {
    let mut bits = start | 65536;
    let mut value = seed;
    loop {
        value = (((value + (bits & 255)) & 16777215) * multiplier) & 16777215;
        if bits < 256 {
            return value;
        }
        bits /= 256;
    }
}

fn main() {
    let file_content = read_text();
    let lines: Vec<&str> = file_content.lines().collect();

    // The program only stops when a generated number equals register 0, so the
    // program is this same loop written directly, reading its two constants from
    // the input (the first line is the #ip one)
    let seed = numbers_in(lines[8])[0];
    let multiplier = numbers_in(lines[12])[1];

    // Part 1: the first number generated stops the program soonest.
    // Part 2: the numbers end up repeating, so the last new one takes the longest
    let mut seen = HashSet::new();
    let mut value = next_value(0, seed, multiplier);
    let part_1_res = value;
    let mut part_2_res = 0;
    while seen.insert(value) {
        part_2_res = value;
        value = next_value(value, seed, multiplier);
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
