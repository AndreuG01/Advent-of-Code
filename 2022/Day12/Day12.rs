use std::collections::{HashSet, VecDeque};

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn height(c: u8) -> i32 {
    match c {
        b'S' => b'a' as i32,
        b'E' => b'z' as i32,
        _ => c as i32,
    }
}

// Breadth first search. It goes backwards from the end, so both parts can start from E:
// going from a to b backwards is a forwards step from b to a
fn shortest_path(grid: &[Vec<u8>], start: (i32, i32), goals: &HashSet<(i32, i32)>) -> i32 {
    let (rows, columns) = (grid.len() as i32, grid[0].len() as i32);
    let mut visited = HashSet::from([start]);
    let mut queue = VecDeque::from([(start, 0)]);
    while let Some(((i, j), cost)) = queue.pop_front() {
        if goals.contains(&(i, j)) {
            return cost;
        }
        for (x, y) in [(i + 1, j), (i - 1, j), (i, j + 1), (i, j - 1)] {
            if x < 0 || x >= rows || y < 0 || y >= columns || visited.contains(&(x, y)) {
                continue;
            }
            if height(grid[i as usize][j as usize]) <= height(grid[x as usize][y as usize]) + 1 {
                visited.insert((x, y));
                queue.push_back(((x, y), cost + 1));
            }
        }
    }
    -1
}

fn main() {
    let file_content = read_text();

    let grid: Vec<Vec<u8>> = file_content.lines().map(|line| line.bytes().collect()).collect();

    let mut start = (0, 0);
    let mut end = (0, 0);
    let mut lowest = HashSet::new();
    for (i, row) in grid.iter().enumerate() {
        for (j, c) in row.iter().enumerate() {
            let position = (i as i32, j as i32);
            if *c == b'S' {
                start = position;
            }
            if *c == b'E' {
                end = position;
            }
            if height(*c) == b'a' as i32 {
                lowest.insert(position);
            }
        }
    }

    let part_1_res = shortest_path(&grid, end, &HashSet::from([start]));
    let part_2_res = shortest_path(&grid, end, &lowest);

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
