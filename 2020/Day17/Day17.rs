use std::collections::{HashMap, HashSet};
use std::env;
use std::fs;

// Each cube is stored as one number, with a coordinate every 6 bits,
// so moving to a neighbour is just adding a number. The cubes never go
// further than 6 from the input, so the coordinates fit
const BASE: i32 = 64;
const CENTRE: i32 = 16;

fn boot(lines: &[&str], dimensions: u32) -> usize {
    // Only the active cubes are stored, because the grid is infinite
    let z_w_centre: i32 = (2..dimensions).map(|i| CENTRE * BASE.pow(i)).sum();
    let mut active = HashSet::new();
    for (y, line) in lines.iter().enumerate() {
        for (x, char) in line.chars().enumerate() {
            if char == '#' {
                active.insert(x as i32 + CENTRE + (y as i32 + CENTRE) * BASE + z_w_centre);
            }
        }
    }

    let mut offsets = vec![0];
    for i in 0..dimensions {
        let mut new_offsets = Vec::new();
        for offset in &offsets {
            for step in -1..=1 {
                new_offsets.push(offset + step * BASE.pow(i));
            }
        }
        offsets = new_offsets;
    }
    offsets.retain(|&offset| offset != 0);

    for _ in 0..6 {
        // Every active cube adds 1 to all its neighbours
        let mut counts: HashMap<i32, i32> = HashMap::new();
        for cube in &active {
            for offset in &offsets {
                *counts.entry(cube + offset).or_insert(0) += 1;
            }
        }
        active = counts
            .iter()
            .filter(|(cube, &count)| count == 3 || (count == 2 && active.contains(cube)))
            .map(|(&cube, _)| cube)
            .collect();
    }

    active.len()
}

fn main() {
    let path = env::args().nth(1).unwrap();
    let file_content = fs::read_to_string(path).unwrap();
    let lines: Vec<&str> = file_content.lines().collect();

    println!("Part 1 res: {}", boot(&lines, 3));
    println!("Part 2 res: {}", boot(&lines, 4));
}
