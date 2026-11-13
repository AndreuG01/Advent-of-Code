use std::collections::{HashMap, HashSet};

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

const CLEAN: u8 = 0;
const INFECTED: u8 = 2;
const FLAGGED: u8 = 3;

fn main() {
    let file_content = read_text();
    let lines: Vec<&str> = file_content.lines().collect();

    let mut part_1_res = 0;
    let mut part_2_res = 0;

    let mut infected: HashSet<(i32, i32)> = HashSet::new();
    for (row, line) in lines.iter().enumerate() {
        for (col, node) in line.chars().enumerate() {
            if node == '#' {
                infected.insert((row as i32, col as i32));
            }
        }
    }
    let first_infected = infected.clone();

    let start = ((lines.len() / 2) as i32, (lines[0].len() / 2) as i32);
    let (mut row, mut col) = start;
    let (mut d_row, mut d_col) = (-1, 0);
    for _ in 0..10_000 {
        if infected.contains(&(row, col)) {
            (d_row, d_col) = (d_col, -d_row); // right
            infected.remove(&(row, col));
        } else {
            (d_row, d_col) = (-d_col, d_row); // left
            infected.insert((row, col));
            part_1_res += 1;
        }
        row += d_row;
        col += d_col;
    }

    // Part 2: nodes go clean -> weakened -> infected -> flagged -> clean
    let mut nodes: HashMap<(i32, i32), u8> = first_infected.iter().map(|&node| (node, INFECTED)).collect();
    (row, col) = start;
    (d_row, d_col) = (-1, 0);
    for _ in 0..10_000_000 {
        let state = nodes.entry((row, col)).or_insert(CLEAN);
        match *state {
            CLEAN => (d_row, d_col) = (-d_col, d_row),   // left
            INFECTED => (d_row, d_col) = (d_col, -d_row), // right
            FLAGGED => (d_row, d_col) = (-d_row, -d_col), // back
            _ => part_2_res += 1,                         // a weakened node becomes infected
        }
        *state = (*state + 1) % 4;
        row += d_row;
        col += d_col;
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
