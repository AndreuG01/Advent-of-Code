fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn is_valid_1(nums: &[i32]) -> bool {
    let differences: Vec<i32> = nums.windows(2).map(|pair| pair[1] - pair[0]).collect();
    // Valid if all increasing or decreasing, that is, all differences are positive or negative
    if !(differences.iter().all(|&diff| diff > 0) || differences.iter().all(|&diff| diff < 0)) {
        return false;
    }
    differences.iter().all(|diff| diff.abs() >= 1 && diff.abs() <= 3)
}

fn is_valid_2(nums: &[i32]) -> bool {
    for i in 0..nums.len() {
        let mut tmp = nums.to_vec();
        tmp.remove(i);
        if is_valid_1(&tmp) {
            return true;
        }
    }
    false
}

fn main() {
    let file_content = read_text();

    let mut part_1_res = 0;
    let mut part_2_res = 0;
    for line in file_content.lines() {
        let line_nums: Vec<i32> = line.split_whitespace().map(|num| num.parse().unwrap()).collect();
        if is_valid_1(&line_nums) {
            part_1_res += 1;
        }
        if is_valid_2(&line_nums) {
            part_2_res += 1;
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
