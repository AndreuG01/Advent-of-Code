use std::collections::HashMap;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

// (x, y) = num_stones --> num_stones generated if stone with id x is splitted y times
fn recursive_solve(stone: u64, num_times: u32, all_splits: &mut HashMap<(u64, u32), u64>) -> u64 {
    if let Some(&res) = all_splits.get(&(stone, num_times)) {
        return res;
    }
    let digits = stone.to_string();
    let res = if num_times == 0 {
        1
    } else if stone == 0 {
        recursive_solve(1, num_times - 1, all_splits)
    } else if digits.len() % 2 == 0 {
        let (left, right) = digits.split_at(digits.len() / 2);
        recursive_solve(left.parse().unwrap(), num_times - 1, all_splits)
            + recursive_solve(right.parse().unwrap(), num_times - 1, all_splits)
    } else {
        recursive_solve(stone * 2024, num_times - 1, all_splits)
    };
    all_splits.insert((stone, num_times), res);
    res
}

fn main() {
    let file_content = read_text();

    let mut all_splits = HashMap::new();
    let mut part_1_res = 0;
    let mut part_2_res = 0;
    for stone in file_content.split(' ') {
        let stone: u64 = stone.parse().unwrap();
        part_1_res += recursive_solve(stone, 25, &mut all_splits);
        part_2_res += recursive_solve(stone, 75, &mut all_splits);
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
