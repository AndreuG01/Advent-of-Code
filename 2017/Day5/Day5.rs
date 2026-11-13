fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn count_steps(mut offsets: Vec<i32>, strange: bool) -> i32 {
    let mut position: i32 = 0;
    let mut steps = 0;
    while position >= 0 && (position as usize) < offsets.len() {
        let jump = offsets[position as usize];
        offsets[position as usize] += if strange && jump >= 3 { -1 } else { 1 };
        position += jump;
        steps += 1;
    }
    steps
}

fn main() {
    let file_content = read_text();
    let offsets: Vec<i32> = file_content.lines().map(|line| line.parse().unwrap()).collect();

    let part_1_res = count_steps(offsets.clone(), false);
    let part_2_res = count_steps(offsets, true);

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
