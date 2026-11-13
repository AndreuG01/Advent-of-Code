fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

const BLOCK_LENGTH: usize = 18;
const NUM_DIGITS: usize = 14;

fn value_of(line: &str) -> i32 {
    line.split(' ').nth(2).unwrap().parse().unwrap()
}

// The program is 14 almost equal blocks, one per digit, that use z as a stack of base 26 numbers.
// Blocks with "div z 1" push digit + C. Blocks with "div z 26" pop it, and z only ends at 0 if
// every one of them finds digit = previous digit + C + B, with B from "add x B" and C from "add y C".
fn find_model_number(lines: &[&str], largest: bool) -> String {
    let mut digits = [0; NUM_DIGITS];
    let mut stack = vec![];
    for i in 0..NUM_DIGITS {
        let divide = value_of(lines[i * BLOCK_LENGTH + 4]);
        let b = value_of(lines[i * BLOCK_LENGTH + 5]);
        let c = value_of(lines[i * BLOCK_LENGTH + 15]);
        if divide == 1 {
            stack.push((i, c));
        } else {
            let (previous, previous_c) = stack.pop().unwrap();
            let difference = previous_c + b; // digits[i] = digits[previous] + difference
            digits[previous] = if largest { 9.min(9 - difference) } else { 1.max(1 - difference) };
            digits[i] = digits[previous] + difference;
        }
    }
    digits.iter().map(|digit| digit.to_string()).collect()
}

fn main() {
    let text = read_text();
    let file_content: Vec<&str> = text.lines().collect();

    let part_1_res = find_model_number(&file_content, true);
    let part_2_res = find_model_number(&file_content, false);

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
