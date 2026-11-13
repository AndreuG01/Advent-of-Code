fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn main() {
    let file_content = read_text();

    let mut calories: Vec<i32> = file_content
        .split("\n\n")
        .map(|elf| elf.lines().map(|num| num.parse::<i32>().unwrap()).sum())
        .collect();
    calories.sort();
    calories.reverse();

    let part_1_res = calories[0];
    let part_2_res: i32 = calories[..3].iter().sum();

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
