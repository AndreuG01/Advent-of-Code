use std::cmp::Reverse;
use std::collections::BinaryHeap;

// Dijkstra. After each move the crucible must turn, so the state only needs
// the position and whether the last move was horizontal or vertical
fn least_heat_loss(grid: &[Vec<i64>], min_straight: i64, max_straight: i64) -> i64 {
    let num_rows = grid.len() as i64;
    let num_cols = grid[0].len() as i64;

    let mut queue = BinaryHeap::from([Reverse((0, 0i64, 0i64, 0usize)), Reverse((0, 0, 0, 1))]);
    let mut best = vec![i64::MAX; (num_rows * num_cols * 2) as usize];

    while let Some(Reverse((heat, row, col, vertical))) = queue.pop() {
        if row == num_rows - 1 && col == num_cols - 1 {
            return heat;
        }
        let key = ((row * num_cols + col) * 2) as usize + vertical;
        if best[key] <= heat {
            continue;
        }
        best[key] = heat;

        // Turn and go straight for every allowed distance, on both sides
        for sign in [-1, 1] {
            let mut new_heat = heat;
            for steps in 1..=max_straight {
                let new_row = row + if vertical == 1 { 0 } else { sign * steps };
                let new_col = col + if vertical == 1 { sign * steps } else { 0 };
                if new_row < 0 || new_row >= num_rows || new_col < 0 || new_col >= num_cols {
                    break;
                }
                new_heat += grid[new_row as usize][new_col as usize];
                if steps >= min_straight {
                    queue.push(Reverse((new_heat, new_row, new_col, 1 - vertical)));
                }
            }
        }
    }
    -1
}

fn main() {
    let path = std::env::args().nth(1).unwrap();
    let file_content = std::fs::read_to_string(path).unwrap();
    let grid: Vec<Vec<i64>> = file_content.lines().map(|line| line.bytes().map(|c| (c - b'0') as i64).collect()).collect();

    println!("Part 1 res: {}", least_heat_loss(&grid, 1, 3));
    println!("Part 2 res: {}", least_heat_loss(&grid, 4, 10));
}
