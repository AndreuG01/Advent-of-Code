fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn main() {
    let file_content = read_text();

    // Fish with the same timer behave the same, so only count how many there are
    let mut fish_per_timer = [0u64; 9];
    for number in file_content.split(',') {
        fish_per_timer[number.parse::<usize>().unwrap()] += 1;
    }

    let mut part_1_res = 0;

    for day in 0..256 {
        fish_per_timer.rotate_left(1);
        fish_per_timer[6] += fish_per_timer[8];
        if day == 79 {
            part_1_res = fish_per_timer.iter().sum();
        }
    }
    let part_2_res: u64 = fish_per_timer.iter().sum();

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
