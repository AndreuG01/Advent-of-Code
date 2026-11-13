fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn snafu_to_decimal(snafu: &str) -> i64 {
    let mut number = 0;
    for c in snafu.chars() {
        let digit = match c {
            '=' => -2,
            '-' => -1,
            _ => c.to_digit(10).unwrap() as i64,
        };
        number = number * 5 + digit;
    }
    number
}

fn decimal_to_snafu(mut number: i64) -> String {
    let mut snafu = String::new();
    while number > 0 {
        // The digits go from -2 to 2, so shift by 2 to use a normal base 5 digit
        let digit = (number + 2) % 5;
        snafu.insert(0, "=-012".chars().nth(digit as usize).unwrap());
        number = (number + 2) / 5;
    }
    snafu
}

fn main() {
    let file_content = read_text();

    let total: i64 = file_content.lines().map(snafu_to_decimal).sum();

    let part_1_res = decimal_to_snafu(total);
    let part_2_res = 0; // Day 25 has no puzzle for part 2

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
