fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn react(polymer: impl Iterator<Item = u8>) -> usize {
    // Same letter, opposite case: their codes differ by exactly 32
    let mut stack: Vec<u8> = vec![];
    for unit in polymer {
        if !stack.is_empty() && stack[stack.len() - 1].abs_diff(unit) == 32 {
            stack.pop();
        } else {
            stack.push(unit);
        }
    }
    stack.len()
}

fn main() {
    let file_content = read_text();
    let polymer = file_content.as_bytes();

    let part_1_res = react(polymer.iter().copied());

    let part_2_res = (b'a'..=b'z')
        .map(|letter| react(polymer.iter().copied().filter(|unit| unit.to_ascii_lowercase() != letter)))
        .min()
        .unwrap();

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
