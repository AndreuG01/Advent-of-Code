use std::collections::HashSet;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn main() {
    let file_content = read_text();

    let mut part_2_res = 0;

    // North, east, south, west: turning right moves one place forward in this list
    let directions = [(0, 1), (1, 0), (0, -1), (-1, 0)];

    let (mut x, mut y, mut facing): (i32, i32, usize) = (0, 0, 0);
    let mut visited = HashSet::from([(0, 0)]);
    for instruction in file_content.split(", ") {
        let (turn, blocks) = instruction.split_at(1);
        let blocks: i32 = blocks.parse().unwrap();
        facing = (facing + if turn == "R" { 1 } else { 3 }) % 4;
        let (dx, dy) = directions[facing];
        // Walk block by block: part 2 also counts the corners we only pass through
        for _ in 0..blocks {
            x += dx;
            y += dy;
            if visited.contains(&(x, y)) && part_2_res == 0 {
                part_2_res = x.abs() + y.abs();
            }
            visited.insert((x, y));
        }
    }

    let part_1_res = x.abs() + y.abs();

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
