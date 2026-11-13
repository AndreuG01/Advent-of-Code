fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn main() {
    let steps: usize = read_text().parse().unwrap();

    let mut buffer = vec![0];
    let mut position = 0;
    for value in 1..2018 {
        position = (position + steps) % buffer.len() + 1;
        buffer.insert(position, value);
    }
    let part_1_res = buffer[(position + 1) % buffer.len()];
    let mut part_2_res = 0;

    // Part 2: 0 never moves from the front, so only inserts at position 1 matter
    // and the buffer itself is not needed
    position = 0;
    for value in 1..=50_000_000 {
        position = (position + steps) % value + 1;
        if position == 1 {
            part_2_res = value;
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
