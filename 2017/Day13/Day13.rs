fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn caught(depth: i32, scan_range: i32, delay: i32) -> bool {
    // A scanner is back at the top every 2 * (range - 1) picoseconds
    (depth + delay) % (2 * (scan_range - 1)) == 0
}

fn main() {
    let file_content = read_text();

    let layers: Vec<(i32, i32)> = file_content
        .lines()
        .map(|line| {
            let (depth, scan_range) = line.split_once(": ").unwrap();
            (depth.parse().unwrap(), scan_range.parse().unwrap())
        })
        .collect();

    let mut part_1_res = 0;
    let mut part_2_res = 0;

    for &(depth, scan_range) in &layers {
        if caught(depth, scan_range, 0) {
            part_1_res += depth * scan_range;
        }
    }

    while layers.iter().any(|&(depth, scan_range)| caught(depth, scan_range, part_2_res)) {
        part_2_res += 1;
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
