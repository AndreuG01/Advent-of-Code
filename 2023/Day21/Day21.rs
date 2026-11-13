use std::collections::HashSet;

const DIRECTIONS: [(i64, i64); 4] = [(-1, 0), (1, 0), (0, -1), (0, 1)];

// The map repeats forever, and the frontier grows in a regular way: the plots
// reachable every two map widths follow a quadratic. Walks until the second
// differences settle, then extends the sequence up to the target
fn infinite_counts(grid: &[&[u8]], start: (i64, i64), target: i64) -> i64 {
    let num_rows = grid.len() as i64;
    let num_cols = grid[0].len() as i64;
    let period = 2 * num_rows;
    let remainder = target % period;

    let mut visited = HashSet::from([start]);
    let mut frontier = vec![start];
    let mut reached = [1, 0]; // Plots first reached at an even and at an odd number of steps
    let mut values: Vec<i64> = vec![];
    let mut step = 0;
    loop {
        if step % period == remainder {
            values.push(reached[(step % 2) as usize]);
            if step == target {
                return values[values.len() - 1];
            }
            if values.len() >= 5 {
                let first_diffs: Vec<i64> = values.windows(2).map(|pair| pair[1] - pair[0]).collect();
                let second_diffs: Vec<i64> = first_diffs.windows(2).map(|pair| pair[1] - pair[0]).collect();
                let last = second_diffs.len() - 1;
                if second_diffs[last] == second_diffs[last - 1] && second_diffs[last] == second_diffs[last - 2] {
                    let remaining = (target - step) / period;
                    return values[values.len() - 1] + remaining * first_diffs[first_diffs.len() - 1]
                        + second_diffs[last] * remaining * (remaining + 1) / 2;
                }
            }
        }

        step += 1;
        let mut new_frontier = vec![];
        for (row, col) in frontier {
            for (row_dir, col_dir) in DIRECTIONS {
                let new_pos = (row + row_dir, col + col_dir);
                let tile = grid[new_pos.0.rem_euclid(num_rows) as usize][new_pos.1.rem_euclid(num_cols) as usize];
                if tile != b'#' && visited.insert(new_pos) {
                    new_frontier.push(new_pos);
                }
            }
        }
        reached[(step % 2) as usize] += new_frontier.len() as i64;
        frontier = new_frontier;
    }
}

fn main() {
    let path = std::env::args().nth(1).unwrap();
    let text = std::fs::read_to_string(&path).unwrap();
    let file_content: Vec<&[u8]> = text.lines().map(|line| line.as_bytes()).collect();

    let num_rows = file_content.len() as i64;
    let num_cols = file_content[0].len() as i64;

    let mut start = (0, 0);
    for (i, line) in file_content.iter().enumerate() {
        if let Some(col) = line.iter().position(|c| *c == b'S') {
            start = (i as i64, col as i64);
        }
    }

    // The example asks for 6 steps instead of 64
    let example = path.contains("example");
    let steps = if example { 6 } else { 64 };

    let mut reachable = HashSet::from([start]);
    for _ in 0..steps {
        let mut new_reachable = HashSet::new();
        for (row, col) in reachable {
            for (row_dir, col_dir) in DIRECTIONS {
                let (new_row, new_col) = (row + row_dir, col + col_dir);
                if 0 <= new_row && new_row < num_rows && 0 <= new_col && new_col < num_cols
                    && file_content[new_row as usize][new_col as usize] != b'#' {
                    new_reachable.insert((new_row, new_col));
                }
            }
        }
        reachable = new_reachable;
    }

    let part_1_res = reachable.len();

    // The example gives the result for 5000 steps
    let part_2_res = infinite_counts(&file_content, start, if example { 5000 } else { 26501365 });

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
