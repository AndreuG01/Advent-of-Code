fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn captcha(digits: &[u8], distance: usize) -> u32 {
    let mut total = 0;
    for i in 0..digits.len() {
        if digits[i] == digits[(i + distance) % digits.len()] {
            // the list is circular
            total += (digits[i] - b'0') as u32;
        }
    }
    total
}

fn main() {
    let file_content = read_text();
    let digits = file_content.as_bytes();

    let part_1_res = captcha(digits, 1);
    let part_2_res = captcha(digits, digits.len() / 2);

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
