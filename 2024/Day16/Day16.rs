use std::cmp::Reverse;
use std::collections::BinaryHeap;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

const INF: i32 = i32::MAX;
const DIRECTIONS: [(i32, i32); 4] = [(0, 1), (1, 0), (0, -1), (-1, 0)];

fn state_id(x: usize, y: usize, direction: usize, num_cols: usize) -> usize {
    (x * num_cols + y) * 4 + direction
}

// Cheapest cost of every (tile, facing) state from the sources. When searching
// backwards from E, moves go against the facing direction.
fn state_costs(maze: &[&[u8]], sources: &[(usize, usize, usize)], backwards: bool) -> Vec<i32> {
    let num_cols = maze[0].len();
    let mut costs = vec![INF; maze.len() * num_cols * 4];
    let mut queue = BinaryHeap::new();
    for &(x, y, direction) in sources {
        queue.push(Reverse((0, x, y, direction)));
    }
    while let Some(Reverse((score, x, y, direction))) = queue.pop() {
        let id = state_id(x, y, direction, num_cols);
        if costs[id] != INF {
            continue;
        }
        costs[id] = score;

        // Moving one step, or turning 90 degrees on the spot
        let step = if backwards { -1 } else { 1 };
        let nx = (x as i32 + step * DIRECTIONS[direction].0) as usize;
        let ny = (y as i32 + step * DIRECTIONS[direction].1) as usize;
        if maze[nx][ny] != b'#' {
            queue.push(Reverse((score + 1, nx, ny, direction)));
        }
        queue.push(Reverse((score + 1000, x, y, (direction + 1) % 4)));
        queue.push(Reverse((score + 1000, x, y, (direction + 3) % 4)));
    }
    costs
}

fn main() {
    let file_content = read_text();
    let maze: Vec<&[u8]> = file_content.lines().map(|line| line.as_bytes()).collect();
    let (num_rows, num_cols) = (maze.len(), maze[0].len());

    let (mut start_pos, mut end_pos) = ((0, 0), (0, 0));
    for x in 0..num_rows {
        for y in 0..num_cols {
            if maze[x][y] == b'E' {
                end_pos = (x, y);
            } else if maze[x][y] == b'S' {
                start_pos = (x, y);
            }
        }
    }

    let from_start = state_costs(&maze, &[(start_pos.0, start_pos.1, 0)], false);
    let ends: Vec<(usize, usize, usize)> = (0..4).map(|direction| (end_pos.0, end_pos.1, direction)).collect();
    let from_end = state_costs(&maze, &ends, true);

    let best_score = (0..4).map(|direction| from_start[state_id(end_pos.0, end_pos.1, direction, num_cols)]).min().unwrap();
    println!("Part 1 res: {}", best_score);

    // A state is on a best path when the cheapest way from S to it plus the
    // cheapest way from it to E adds up to the best score
    let mut part_2_res = 0;
    for x in 0..num_rows {
        for y in 0..num_cols {
            let on_best_path = (0..4).any(|direction| {
                let id = state_id(x, y, direction, num_cols);
                from_start[id] != INF && from_end[id] != INF && from_start[id] + from_end[id] == best_score
            });
            if on_best_path {
                part_2_res += 1;
            }
        }
    }
    println!("Part 2 res: {}", part_2_res);
}
