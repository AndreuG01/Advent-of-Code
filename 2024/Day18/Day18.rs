use std::collections::VecDeque;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

// Number of tiles of the shortest path, or 0 if there is no path
fn bfs_path(blocked_positions: &[(i32, i32)], dims: i32) -> i32 {
    // Tiles on the way here, -1 if blocked
    let mut tiles = vec![vec![0; dims as usize]; dims as usize];
    for &(x, y) in blocked_positions {
        tiles[x as usize][y as usize] = -1;
    }

    let mut queue = VecDeque::from([(0, 0)]);
    tiles[0][0] = 1;
    while let Some((x, y)) = queue.pop_front() {
        let current = tiles[x as usize][y as usize];
        if x == dims - 1 && y == dims - 1 {
            return current;
        }
        for (dx, dy) in [(-1, 0), (1, 0), (0, -1), (0, 1)] {
            let (nx, ny) = (x + dx, y + dy);
            if nx >= 0 && nx < dims && ny >= 0 && ny < dims && tiles[nx as usize][ny as usize] == 0 {
                tiles[nx as usize][ny as usize] = current + 1;
                queue.push_back((nx, ny));
            }
        }
    }
    0
}

fn main() {
    let file_content = read_text();

    let num_bytes = 1024;
    let mut blocked_positions = vec![];
    for line in file_content.lines() {
        let (x, y) = line.split_once(',').unwrap();
        blocked_positions.push((y.parse::<i32>().unwrap(), x.parse::<i32>().unwrap()));
    }
    let part1_blocked_positions = &blocked_positions[..blocked_positions.len().min(num_bytes + 1)];

    let dims = 71;
    let part_1_res = bfs_path(part1_blocked_positions, dims) - 1;

    // Binary search for part 2, to do a "speeded up brute force approach"
    let (mut left, mut right) = (0, blocked_positions.len() as i32 - 1);
    let mut first_failure = -1;
    while left <= right {
        let idx = left + (right - left) / 2;
        if bfs_path(&blocked_positions[..idx as usize], dims) > 0 {
            left = idx + 1;
        } else {
            first_failure = idx;
            right = idx - 1;
        }
    }

    // Reverse it because we have reversed it when reading the input. Without
    // any failure the index counts from the end, as a negative index does in Python.
    let mut last = first_failure - 1;
    if last < 0 {
        last += blocked_positions.len() as i32;
    }
    let first_pos = blocked_positions[last as usize];

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {},{}", first_pos.1, first_pos.0);
}
