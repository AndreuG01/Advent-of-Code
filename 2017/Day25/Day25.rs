use std::collections::HashMap;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn last_word(line: &str) -> &str {
    line.trim_end_matches(|c| c == '.' || c == ':').split_whitespace().last().unwrap()
}

fn main() {
    let file_content = read_text();

    let (header, blocks) = file_content.split_once("\n\n").unwrap();
    let header: Vec<&str> = header.lines().collect();
    let mut state = last_word(header[0]);
    let steps: usize = header[1].split_whitespace().nth(5).unwrap().parse().unwrap();

    // rules[state][value] = (value to write, cursor movement, next state)
    let mut rules: HashMap<&str, Vec<(i32, i32, &str)>> = HashMap::new();
    for block in blocks.split("\n\n") {
        let lines: Vec<&str> = block.lines().map(last_word).collect();
        let rule = |first: usize| {
            let movement = if lines[first + 1] == "right" { 1 } else { -1 };
            (lines[first].parse().unwrap(), movement, lines[first + 2])
        };
        rules.insert(lines[0], vec![rule(2), rule(6)]);
    }

    let mut tape: HashMap<i32, i32> = HashMap::new();
    let mut cursor = 0;
    for _ in 0..steps {
        let slot = tape.entry(cursor).or_insert(0);
        let (write, movement, next_state) = rules[state][*slot as usize];
        *slot = write;
        cursor += movement;
        state = next_state;
    }

    let part_1_res: i32 = tape.values().sum();
    let part_2_res = 0;

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
