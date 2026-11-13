fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn main() {
    let file_content = read_text();
    let schematics: Vec<Vec<&[u8]>> = file_content
        .split("\n\n")
        .map(|block| block.lines().map(|line| line.as_bytes()).collect())
        .collect();

    let mut locks = vec![];
    let mut keys = vec![];
    for schematic in &schematics {
        // Height of each column, not counting the full row at the top (locks) or
        // at the bottom (keys)
        let heights: Vec<i32> = (0..schematic[0].len())
            .map(|col| schematic.iter().filter(|row| row[col] == b'#').count() as i32 - 1)
            .collect();
        if schematic[0][0] == b'#' {
            locks.push(heights);
        } else {
            keys.push(heights);
        }
    }

    // The space a pin and a key can share is everything between the top and bottom rows
    let space = schematics[0].len() as i32 - 2;

    let mut part_1_res = 0;
    for lock in &locks {
        for key in &keys {
            if lock.iter().zip(key).all(|(pin, cut)| pin + cut <= space) {
                part_1_res += 1;
            }
        }
    }

    println!("Part 1 res: {}", part_1_res);
}
