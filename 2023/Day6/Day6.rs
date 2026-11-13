fn compute_combinations(time: u64, distance: u64) -> u64 {
    (0..=time).filter(|j| j * (time - j) > distance).count() as u64
}

fn main() {
    let path = std::env::args().nth(1).unwrap();
    let file_content = std::fs::read_to_string(path).unwrap();
    let lines: Vec<Vec<&str>> = file_content.lines().map(|line| line.split_whitespace().skip(1).collect()).collect();
    let times = &lines[0];
    let distances = &lines[1];

    let mut part1_res = 1;
    for i in 0..times.len() {
        part1_res *= compute_combinations(times[i].parse().unwrap(), distances[i].parse().unwrap());
    }

    let time_part2: u64 = times.concat().parse().unwrap();
    let distance_part2: u64 = distances.concat().parse().unwrap();
    let part2_res = compute_combinations(time_part2, distance_part2);

    println!("Part 1 res: {}", part1_res);
    println!("Part 2 res: {}", part2_res);
}
