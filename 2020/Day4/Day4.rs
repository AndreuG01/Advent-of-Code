use std::collections::HashMap;
use std::env;
use std::fs;

const REQUIRED: [&str; 7] = ["byr", "iyr", "eyr", "hgt", "hcl", "ecl", "pid"];

fn is_digits(value: &str) -> bool {
    !value.is_empty() && value.chars().all(|c| c.is_ascii_digit())
}

fn valid_year(value: &str, low: i32, high: i32) -> bool {
    if value.len() != 4 || !is_digits(value) {
        return false;
    }
    let year: i32 = value.parse().unwrap();
    low <= year && year <= high
}

fn valid_height(value: &str) -> bool {
    if value.len() < 3 {
        return false;
    }
    let (number, unit) = value.split_at(value.len() - 2);
    if !is_digits(number) {
        return false;
    }
    let height: i32 = number.parse().unwrap();
    match unit {
        "cm" => 150 <= height && height <= 193,
        "in" => 59 <= height && height <= 76,
        _ => false,
    }
}

fn valid_values(passport: &HashMap<&str, &str>) -> bool {
    let hair = passport["hcl"];
    valid_year(passport["byr"], 1920, 2002)
        && valid_year(passport["iyr"], 2010, 2020)
        && valid_year(passport["eyr"], 2020, 2030)
        && valid_height(passport["hgt"])
        && hair.len() == 7
        && hair.starts_with('#')
        && hair[1..].chars().all(|c| "0123456789abcdef".contains(c))
        && ["amb", "blu", "brn", "gry", "grn", "hzl", "oth"].contains(&passport["ecl"])
        && passport["pid"].len() == 9
        && is_digits(passport["pid"])
}

fn main() {
    let path = env::args().nth(1).unwrap();
    let file_content = fs::read_to_string(path).unwrap();

    let mut part_1_res = 0;
    let mut part_2_res = 0;

    for block in file_content.trim().split("\n\n") {
        let passport: HashMap<&str, &str> = block
            .split_whitespace()
            .map(|field| field.split_once(':').unwrap())
            .collect();
        if REQUIRED.iter().all(|key| passport.contains_key(key)) {
            part_1_res += 1;
            if valid_values(&passport) {
                part_2_res += 1;
            }
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
