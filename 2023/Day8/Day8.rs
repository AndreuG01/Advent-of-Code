use std::collections::HashMap;

fn gcd(a: u64, b: u64) -> u64 {
    if b == 0 { a } else { gcd(b, a % b) }
}

fn solve(start_nodes: &[&str], instructions: &[u8], positions: &HashMap<&str, (&str, &str)>) -> u64 {
    let mut res = 1;
    for node in start_nodes {
        let mut num_steps = 0;
        let mut search_pos = *node;
        while !search_pos.ends_with('Z') {
            let dir = instructions[num_steps % instructions.len()];
            let (left, right) = positions[search_pos];
            search_pos = if dir == b'L' { left } else { right };
            num_steps += 1;
        }
        res = res / gcd(res, num_steps as u64) * num_steps as u64;
    }
    res
}

fn main() {
    let path = std::env::args().nth(1).unwrap();
    let file_content = std::fs::read_to_string(path).unwrap();
    let lines: Vec<&str> = file_content.lines().collect();

    let instructions = lines[0].as_bytes();
    let mut positions = HashMap::new();
    for line in &lines[2..] {
        positions.insert(&line[0..3], (&line[7..10], &line[12..15]));
    }

    let part2_start: Vec<&str> = positions.keys().filter(|node| node.ends_with('A')).copied().collect();

    // The second example has no AAA node, so part 1 only runs when it exists
    let part1_res = if positions.contains_key("AAA") { solve(&["AAA"], instructions, &positions) } else { 0 };
    let part2_res = solve(&part2_start, instructions, &positions);

    println!("Part 1 res: {}", part1_res);
    println!("Part 2 res: {}", part2_res);
}
