use std::collections::HashSet;
use std::env;
use std::fs;

fn is_sum_of_two(target: i64, previous: &[i64]) -> bool {
    let seen: HashSet<i64> = previous.iter().copied().collect();
    previous.iter().any(|&val| target - val != val && seen.contains(&(target - val)))
}

fn main() {
    let path = env::args().nth(1).unwrap();
    let file_content = fs::read_to_string(path).unwrap();
    let numbers: Vec<i64> = file_content.lines().map(|line| line.parse().unwrap()).collect();
    let preamble = if numbers.len() < 100 { 5 } else { 25 }; // the example uses a shorter preamble

    let mut part_1_res = 0;
    let mut part_2_res = 0;

    for i in preamble..numbers.len() {
        if !is_sum_of_two(numbers[i], &numbers[i - preamble..i]) {
            part_1_res = numbers[i];
            break;
        }
    }

    // Part 2: all numbers are positive, so a window that grows on the right
    // when the sum is short and shrinks on the left when it is too big finds the range
    let mut start = 0;
    let mut total = 0;
    for end in 0..numbers.len() {
        total += numbers[end];
        while total > part_1_res {
            total -= numbers[start];
            start += 1;
        }
        if total == part_1_res && end > start {
            let window = &numbers[start..=end];
            part_2_res = window.iter().min().unwrap() + window.iter().max().unwrap();
            break;
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
