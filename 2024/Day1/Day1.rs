use std::collections::HashMap;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn main() {
    let file_content = read_text();

    let mut left_nums: Vec<i64> = vec![];
    let mut right_nums: Vec<i64> = vec![];
    for line in file_content.lines() {
        let parsed_line: Vec<i64> = line.split_whitespace().map(|num| num.parse().unwrap()).collect();
        left_nums.push(parsed_line[0]);
        right_nums.push(parsed_line[1]);
    }
    left_nums.sort();
    right_nums.sort();

    let mut right_counter: HashMap<i64, i64> = HashMap::new();
    for &num in &right_nums {
        *right_counter.entry(num).or_insert(0) += 1;
    }

    let part_1_res: i64 = left_nums.iter().zip(&right_nums).map(|(left, right)| (right - left).abs()).sum();
    let part_2_res: i64 = left_nums.iter().map(|num| num * right_counter.get(num).unwrap_or(&0)).sum();

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
