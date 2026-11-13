use std::env;
use std::fs;

// Evaluates from pos to the closing parenthesis.
// Returns the value and the position after it.
// With addition_first, the sums are kept in value and multiplied at the end
fn evaluate(tokens: &[u8], pos: usize, addition_first: bool) -> (i64, usize) {
    let mut product = 1;
    let (mut value, mut pos) = operand(tokens, pos, addition_first);
    while pos < tokens.len() && tokens[pos] != b')' {
        let (right, next_pos) = operand(tokens, pos + 1, addition_first);
        if tokens[pos] == b'+' {
            value += right;
        } else if addition_first {
            product *= value;
            value = right;
        } else {
            value *= right;
        }
        pos = next_pos;
    }
    (product * value, pos)
}

fn operand(tokens: &[u8], pos: usize, addition_first: bool) -> (i64, usize) {
    if tokens[pos] == b'(' {
        let (value, next) = evaluate(tokens, pos + 1, addition_first);
        return (value, next + 1); // skip the ")"
    }
    ((tokens[pos] - b'0') as i64, pos + 1)
}

fn main() {
    let path = env::args().nth(1).unwrap();
    let file_content = fs::read_to_string(path).unwrap();

    let mut part_1_res = 0;
    let mut part_2_res = 0;

    for line in file_content.lines() {
        // All the numbers have one digit, so each character is a token
        let tokens = line.replace(' ', "");
        part_1_res += evaluate(tokens.as_bytes(), 0, false).0;
        part_2_res += evaluate(tokens.as_bytes(), 0, true).0;
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
