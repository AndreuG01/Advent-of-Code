fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn first_time(discs: &[(i64, i64)]) -> i64 {
    let mut time = 0;
    let mut step = 1;
    for (i, &(positions, start)) in discs.iter().enumerate() {
        // The capsule reaches disc i at time + i + 1. Moving by the product of the
        // sizes of the discs already solved keeps those at position 0
        while (start + time + i as i64 + 1) % positions != 0 {
            time += step;
        }
        step *= positions;
    }
    time
}

fn main() {
    let file_content = read_text();

    let mut discs = vec![];
    for line in file_content.lines() {
        // e.g. "Disc #1 has 5 positions; at time=0, it is at position 4."
        let words: Vec<&str> = line.split(' ').collect();
        discs.push((words[3].parse().unwrap(), words[11].trim_end_matches('.').parse().unwrap()));
    }

    println!("Part 1 res: {}", first_time(&discs));
    discs.push((11, 0));
    println!("Part 2 res: {}", first_time(&discs));
}
