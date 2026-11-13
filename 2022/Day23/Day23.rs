use std::collections::{HashMap, HashSet};

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

// N, S, W, E, each with the three positions it needs free
const DIRECTIONS: [[(i32, i32); 3]; 4] = [
    [(-1, -1), (-1, 0), (-1, 1)],
    [(1, -1), (1, 0), (1, 1)],
    [(-1, -1), (0, -1), (1, -1)],
    [(-1, 1), (0, 1), (1, 1)],
];

// Plays one round. Returns if any elf moved.
fn play_round(elves: &mut HashSet<(i32, i32)>, round: usize) -> bool {
    let mut proposals: HashMap<(i32, i32), Vec<(i32, i32)>> = HashMap::new();
    for (row, column) in elves.iter() {
        let has_elf = |offset: &(i32, i32)| elves.contains(&(row + offset.0, column + offset.1));
        if !DIRECTIONS.iter().flatten().any(has_elf) {
            continue;
        }
        for k in 0..4 {
            let direction = DIRECTIONS[(round + k) % 4];
            if !direction.iter().any(has_elf) {
                let target = (row + direction[1].0, column + direction[1].1);
                proposals.entry(target).or_default().push((*row, *column));
                break;
            }
        }
    }

    let mut moved = false;
    for (target, candidates) in proposals {
        if candidates.len() == 1 {
            elves.remove(&candidates[0]);
            elves.insert(target);
            moved = true;
        }
    }
    moved
}

fn main() {
    let file_content = read_text();

    let mut elves = HashSet::new();
    for (row, line) in file_content.lines().enumerate() {
        for (column, c) in line.chars().enumerate() {
            if c == '#' {
                elves.insert((row as i32, column as i32));
            }
        }
    }

    let mut part_1_res = 0;
    let mut round = 0;
    while play_round(&mut elves, round) {
        round += 1;
        if round == 10 {
            let min_row = elves.iter().map(|elf| elf.0).min().unwrap();
            let max_row = elves.iter().map(|elf| elf.0).max().unwrap();
            let min_column = elves.iter().map(|elf| elf.1).min().unwrap();
            let max_column = elves.iter().map(|elf| elf.1).max().unwrap();
            part_1_res = (max_row - min_row + 1) * (max_column - min_column + 1) - elves.len() as i32;
        }
    }
    let part_2_res = round + 1;

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
