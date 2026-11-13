fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn main() {
    let file_content = read_text();

    let mut part_2_res: i64 = 0;

    // The example uses a smaller range of addresses
    let max_ip: i64 = if input_path().contains("example") { 9 } else { 4294967295 };

    let mut ranges: Vec<(i64, i64)> = file_content
        .lines()
        .map(|line| {
            let (start, end) = line.split_once('-').unwrap();
            (start.parse().unwrap(), end.parse().unwrap())
        })
        .collect();
    ranges.sort();

    let mut lowest = None;
    let mut next_free = 0; // lowest address not blocked by the ranges seen so far
    for (start, end) in ranges {
        if start > next_free {
            if lowest.is_none() {
                lowest = Some(next_free);
            }
            part_2_res += start - next_free;
        }
        next_free = next_free.max(end + 1);
    }

    part_2_res += (max_ip + 1 - next_free).max(0);
    let part_1_res = lowest.unwrap_or(next_free);

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
