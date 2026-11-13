use std::env;
use std::fs;

const DIRECTIONS: [(i32, i32); 8] = [(-1, -1), (-1, 0), (-1, 1), (0, -1), (0, 1), (1, -1), (1, 0), (1, 1)];

fn inside(grid: &[Vec<u8>], r: i32, c: i32) -> bool {
    0 <= r && r < grid.len() as i32 && 0 <= c && c < grid[0].len() as i32
}

fn adjacent_seats(grid: &[Vec<u8>], row: usize, col: usize) -> Vec<usize> {
    let mut res = Vec::new();
    for (d_row, d_col) in DIRECTIONS {
        let r = row as i32 + d_row;
        let c = col as i32 + d_col;
        if inside(grid, r, c) && grid[r as usize][c as usize] != b'.' {
            res.push(r as usize * grid[0].len() + c as usize);
        }
    }
    res
}

fn visible_seats(grid: &[Vec<u8>], row: usize, col: usize) -> Vec<usize> {
    let mut res = Vec::new();
    for (d_row, d_col) in DIRECTIONS {
        let mut r = row as i32 + d_row;
        let mut c = col as i32 + d_col;
        while inside(grid, r, c) {
            if grid[r as usize][c as usize] != b'.' {
                res.push(r as usize * grid[0].len() + c as usize);
                break;
            }
            r += d_row;
            c += d_col;
        }
    }
    res
}

fn simulate(grid: &[Vec<u8>], neighbours_of: fn(&[Vec<u8>], usize, usize) -> Vec<usize>, tolerance: usize) -> usize {
    // The neighbours of a seat never change, so they are found only once
    let cols = grid[0].len();
    let mut neighbours = Vec::new();
    for row in 0..grid.len() {
        for col in 0..cols {
            if grid[row][col] != b'.' {
                neighbours.push((row * cols + col, neighbours_of(grid, row, col)));
            }
        }
    }

    let mut occupied = vec![false; grid.len() * cols];
    loop {
        let mut new_occupied = vec![false; grid.len() * cols];
        for (seat, seats) in &neighbours {
            let count = seats.iter().filter(|&&other| occupied[other]).count();
            if (!occupied[*seat] && count == 0) || (occupied[*seat] && count < tolerance) {
                new_occupied[*seat] = true;
            }
        }
        if new_occupied == occupied {
            return occupied.iter().filter(|&&seat| seat).count();
        }
        occupied = new_occupied;
    }
}

fn main() {
    let path = env::args().nth(1).unwrap();
    let file_content = fs::read_to_string(path).unwrap();
    let grid: Vec<Vec<u8>> = file_content.lines().map(|line| line.as_bytes().to_vec()).collect();

    let part_1_res = simulate(&grid, adjacent_seats, 4);
    let part_2_res = simulate(&grid, visible_seats, 5);

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
