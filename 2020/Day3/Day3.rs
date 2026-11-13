use std::env;
use std::fs;

fn count_trees(grid: &[&[u8]], right: usize, down: usize) -> i64 {
    let mut trees = 0;
    let mut col = 0;
    for row in (0..grid.len()).step_by(down) {
        if grid[row][col % grid[row].len()] == b'#' {
            trees += 1; // the pattern repeats to the right
        }
        col += right;
    }
    trees
}

fn main() {
    let path = env::args().nth(1).unwrap();
    let file_content = fs::read_to_string(path).unwrap();
    let grid: Vec<&[u8]> = file_content.lines().map(|line| line.as_bytes()).collect();

    let part_1_res = count_trees(&grid, 3, 1);
    let mut part_2_res = 1;

    for (right, down) in [(1, 1), (3, 1), (5, 1), (7, 1), (1, 2)] {
        part_2_res *= count_trees(&grid, right, down);
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
