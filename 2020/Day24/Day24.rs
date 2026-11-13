use std::collections::{HashMap, HashSet};
use std::env;
use std::fs;

// Hexagons fit in a normal grid if ne and sw are diagonals of it
const DIRECTIONS: [(&str, i32, i32); 6] = [("e", 1, 0), ("w", -1, 0), ("ne", 1, -1), ("nw", 0, -1), ("se", 0, 1), ("sw", -1, 1)];

fn find_tile(line: &str) -> (i32, i32) {
    let (mut x, mut y) = (0, 0);
    let mut i = 0;
    while i < line.len() {
        // n and s always go with the next letter
        let size = if line[i..].starts_with('n') || line[i..].starts_with('s') { 2 } else { 1 };
        let step = &line[i..i + size];
        let direction = DIRECTIONS.iter().find(|direction| direction.0 == step).unwrap();
        x += direction.1;
        y += direction.2;
        i += size;
    }
    (x, y)
}

fn main() {
    let path = env::args().nth(1).unwrap();
    let file_content = fs::read_to_string(path).unwrap();

    let mut black: HashSet<(i32, i32)> = HashSet::new();
    for line in file_content.lines() {
        let tile = find_tile(line);
        if !black.remove(&tile) {
            black.insert(tile); // flips the tile
        }
    }

    let part_1_res = black.len();

    // Part 2: only the black tiles are stored, and each one adds 1 to its neighbours
    for _ in 0..100 {
        let mut counts: HashMap<(i32, i32), i32> = HashMap::new();
        for (x, y) in &black {
            for (_, d_x, d_y) in DIRECTIONS {
                *counts.entry((x + d_x, y + d_y)).or_insert(0) += 1;
            }
        }
        black = counts
            .iter()
            .filter(|(tile, &count)| count == 2 || (count == 1 && black.contains(tile)))
            .map(|(&tile, _)| tile)
            .collect();
    }
    let part_2_res = black.len();

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
