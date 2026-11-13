use std::collections::HashMap;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

// (row, col) of every button
fn button(numeric: bool, key: char) -> (i32, i32) {
    if numeric {
        match key {
            '7' => (0, 0), '8' => (0, 1), '9' => (0, 2),
            '4' => (1, 0), '5' => (1, 1), '6' => (1, 2),
            '1' => (2, 0), '2' => (2, 1), '3' => (2, 2),
            '0' => (3, 1), _ => (3, 2),
        }
    } else {
        match key {
            '^' => (0, 1), 'A' => (0, 2),
            '<' => (1, 0), 'v' => (1, 1), _ => (1, 2),
        }
    }
}

fn candidate_moves(numeric: bool, start: char, end: char) -> Vec<String> {
    // Changing direction as few times as possible is always best, so only try
    // all horizontal moves then all vertical ones, or the other way round,
    // skipping whichever order would sweep the arm over the gap the arms must
    // never point at
    let (r1, c1) = button(numeric, start);
    let (r2, c2) = button(numeric, end);
    let horizontal = (if c2 > c1 { ">" } else { "<" }).repeat((c2 - c1).abs() as usize);
    let vertical = (if r2 > r1 { "v" } else { "^" }).repeat((r2 - r1).abs() as usize);
    let gap = if numeric { (3, 0) } else { (0, 0) };

    let mut moves = vec![];
    if (r1, c2) != gap {
        moves.push(format!("{}{}A", horizontal, vertical));
    }
    if (r2, c1) != gap {
        moves.push(format!("{}{}A", vertical, horizontal));
    }
    moves
}

// Fewest presses on my own keypad needed for the robot `robots` levels away to
// type `sequence`. Every arm starts on A and goes back to A after each press it
// makes, so each move can be solved independently.
fn presses(sequence: &str, robots: i32, numeric: bool, cache: &mut HashMap<(String, i32, bool), i64>) -> i64 {
    if robots == 0 {
        return sequence.len() as i64;
    }
    let key = (sequence.to_string(), robots, numeric);
    if let Some(&total) = cache.get(&key) {
        return total;
    }

    let mut total = 0;
    let mut start = 'A';
    for end in sequence.chars() {
        let mut best = i64::MAX;
        for moves in candidate_moves(numeric, start, end) {
            best = best.min(presses(&moves, robots - 1, false, cache));
        }
        total += best;
        start = end;
    }
    cache.insert(key, total);
    total
}

fn total_complexity(codes: &[&str], robots: i32, cache: &mut HashMap<(String, i32, bool), i64>) -> i64 {
    let mut total = 0;
    for code in codes {
        let number: i64 = code[..code.len() - 1].parse().unwrap();
        total += presses(code, robots, true, cache) * number;
    }
    total
}

fn main() {
    let file_content = read_text();
    let codes: Vec<&str> = file_content.lines().collect();
    let mut cache = HashMap::new();

    // The robot at the door plus the two robots on directional keypads
    println!("Part 1 res: {}", total_complexity(&codes, 3, &mut cache));
    // Part 2: the robot at the door plus 25 robots on directional keypads
    println!("Part 2 res: {}", total_complexity(&codes, 26, &mut cache));
}
