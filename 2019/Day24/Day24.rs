use std::collections::{HashMap, HashSet};

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

type Cell = (i32, i32, i32); // x, y, level

fn flat_neighbours(bug: Cell) -> Vec<Cell> {
    let (x, y, level) = bug;
    let cells = [(x + 1, y, level), (x - 1, y, level), (x, y + 1, level), (x, y - 1, level)];
    cells.into_iter().filter(|cell| 0 <= cell.0 && cell.0 < 5 && 0 <= cell.1 && cell.1 < 5).collect()
}

fn recursive_neighbours(bug: Cell) -> Vec<Cell> {
    let (x, y, level) = bug;
    let mut cells = vec![];
    for (dx, dy) in [(1, 0), (-1, 0), (0, 1), (0, -1)] {
        let (nx, ny) = (x + dx, y + dy);
        if nx < 0 || nx > 4 || ny < 0 || ny > 4 {
            // Out of this grid: the tile next to the centre, one level up
            cells.push((2 + dx, 2 + dy, level - 1));
        } else if (nx, ny) == (2, 2) {
            // Into the centre: the whole facing edge, one level down
            for i in 0..5 {
                if dx != 0 {
                    cells.push((if dx == 1 { 0 } else { 4 }, i, level + 1));
                } else {
                    cells.push((i, if dy == 1 { 0 } else { 4 }, level + 1));
                }
            }
        } else {
            cells.push((nx, ny, level));
        }
    }
    cells
}

fn step(bugs: &HashSet<Cell>, neighbours: fn(Cell) -> Vec<Cell>) -> HashSet<Cell> {
    let mut counts: HashMap<Cell, i32> = HashMap::new();
    for &bug in bugs {
        for cell in neighbours(bug) {
            *counts.entry(cell).or_insert(0) += 1;
        }
    }
    let mut new_bugs = HashSet::new();
    for (cell, count) in counts {
        if count == 1 || (count == 2 && !bugs.contains(&cell)) {
            new_bugs.insert(cell);
        }
    }
    new_bugs
}

fn biodiversity(bugs: &HashSet<Cell>) -> i64 {
    bugs.iter().map(|bug| 1_i64 << (bug.1 * 5 + bug.0)).sum()
}

fn main() {
    let mut bugs = HashSet::new();
    for (y, line) in read_text().lines().enumerate() {
        for (x, c) in line.chars().enumerate() {
            if c == '#' {
                bugs.insert((x as i32, y as i32, 0));
            }
        }
    }

    let mut seen = HashSet::new();
    let mut state = bugs.clone();
    while !seen.contains(&biodiversity(&state)) {
        seen.insert(biodiversity(&state));
        state = step(&state, flat_neighbours);
    }
    let part_1_res = biodiversity(&state);

    let mut state: HashSet<Cell> = bugs.into_iter().filter(|bug| (bug.0, bug.1) != (2, 2)).collect();
    for _ in 0..200 {
        state = step(&state, recursive_neighbours);
    }
    let part_2_res = state.len();

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
