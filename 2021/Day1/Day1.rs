fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn main() {
    let file_content = read_text();

    let numbers: Vec<i32> = file_content.lines().map(|line| line.parse().unwrap()).collect();

    let mut part_1_res = 0;
    let mut part_2_res = 0;

    for i in 1..numbers.len() {
        if numbers[i] > numbers[i - 1] {
            part_1_res += 1;
        }
    }
    for i in 3..numbers.len() {
        let current_sum: i32 = numbers[i - 2..=i].iter().sum();
        let previous_sum: i32 = numbers[i - 3..i].iter().sum();
        if current_sum > previous_sum {
            part_2_res += 1;
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
