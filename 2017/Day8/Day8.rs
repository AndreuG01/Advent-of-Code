use std::collections::HashMap;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn holds(a: i32, comparison: &str, b: i32) -> bool {
    match comparison {
        ">" => a > b,
        "<" => a < b,
        ">=" => a >= b,
        "<=" => a <= b,
        "==" => a == b,
        _ => a != b,
    }
}

fn main() {
    let file_content = read_text();

    let mut part_2_res = 0;

    let mut registers: HashMap<String, i32> = HashMap::new();
    for line in file_content.lines() {
        // e.g. "c inc -20 if c == 10"
        let words: Vec<&str> = line.split_whitespace().collect();
        let amount: i32 = words[2].parse().unwrap();
        let other = *registers.entry(words[4].to_string()).or_insert(0);
        let register = registers.entry(words[0].to_string()).or_insert(0);
        if holds(other, words[5], words[6].parse().unwrap()) {
            *register += if words[1] == "inc" { amount } else { -amount };
            part_2_res = part_2_res.max(*register);
        }
    }

    let part_1_res = registers.values().max().unwrap();

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
