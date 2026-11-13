fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn summatory(number: i32) -> i32 {
    number * (number + 1) / 2
}

fn main() {
    let file_content = read_text();

    let mut numbers: Vec<i32> = file_content.split(',').map(|num| num.parse().unwrap()).collect();
    numbers.sort();

    // If we sort the numbers, the position closer to all the others is the middle one
    let mid_position = numbers[numbers.len() / 2];
    let part_1_res: i32 = numbers.iter().map(|number| (number - mid_position).abs()).sum();

    let part_2_res: i32 = (0..numbers.len() as i32)
        .map(|i| numbers.iter().map(|number| summatory((i - number).abs())).sum())
        .min()
        .unwrap();

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
