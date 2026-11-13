use std::collections::HashSet;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

const DIRECTIONS: [(i32, i32); 4] = [(0, -1), (1, 0), (0, 1), (-1, 0)];

fn in_bounds(grid: &[Vec<u8>], x: i32, y: i32) -> bool {
    x >= 0 && y >= 0 && y < grid.len() as i32 && x < grid[0].len() as i32
}

fn gets_stuck(grid: &[Vec<u8>], start: (i32, i32), extra: (i32, i32)) -> bool {
    let (mut x, mut y) = start;
    let mut dir_idx = 0;
    // Remembering the state only when the guard turns is enough to spot a loop
    let mut turns = HashSet::new();
    loop {
        let (dx, dy) = DIRECTIONS[dir_idx];
        let (nx, ny) = (x + dx, y + dy);
        if !in_bounds(grid, nx, ny) {
            return false;
        }
        if grid[ny as usize][nx as usize] == b'#' || (nx, ny) == extra {
            if !turns.insert((x, y, dir_idx)) {
                return true;
            }
            dir_idx = (dir_idx + 1) % 4;
        } else {
            x = nx;
            y = ny;
        }
    }
}

fn main() {
    let text = read_text();
    let file_content: Vec<Vec<u8>> = text.lines().map(|line| line.as_bytes().to_vec()).collect();

    let mut start = (0, 0);
    for (i, line) in file_content.iter().enumerate() {
        if let Some(found) = line.iter().position(|&char| char == b'^') {
            start = (found as i32, i as i32);
        }
    }

    let mut visited = HashSet::from([start]);
    let (mut x, mut y) = start;
    let mut dir_idx = 0;
    loop {
        let (dx, dy) = DIRECTIONS[dir_idx];
        let (nx, ny) = (x + dx, y + dy);
        if !in_bounds(&file_content, nx, ny) {
            break;
        }
        if file_content[ny as usize][nx as usize] == b'#' {
            dir_idx = (dir_idx + 1) % 4;
        } else {
            x = nx;
            y = ny;
            visited.insert((x, y));
        }
    }
    println!("Part 1 res: {}", visited.len());

    // Part 2: an extra obstruction only changes the route if the guard would
    // walk into it, so the only candidates are the cells of the original route.
    let part_2_res = visited
        .iter()
        .filter(|&&candidate| candidate != start && gets_stuck(&file_content, start, candidate))
        .count();
    println!("Part 2 res: {}", part_2_res);
}
