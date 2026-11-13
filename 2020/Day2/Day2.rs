use std::env;
use std::fs;

fn main() {
    let path = env::args().nth(1).unwrap();
    let file_content = fs::read_to_string(path).unwrap();

    let mut part_1_res = 0;
    let mut part_2_res = 0;

    for line in file_content.lines() {
        // e.g. "1-3 a: abcde"
        let words: Vec<&str> = line.split(' ').collect();
        let (low, high) = words[0].split_once('-').unwrap();
        let low: usize = low.parse().unwrap();
        let high: usize = high.parse().unwrap();
        let letter = words[1].as_bytes()[0];
        let password = words[2].as_bytes();

        let count = password.iter().filter(|&&c| c == letter).count();
        if low <= count && count <= high {
            part_1_res += 1;
        }
        // The positions start at 1, and exactly one of them can have the letter
        if (password[low - 1] == letter) != (password[high - 1] == letter) {
            part_2_res += 1;
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
