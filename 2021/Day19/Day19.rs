use std::collections::{HashMap, HashSet};

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

// Every integer in the text, with its sign
fn find_numbers(text: &str) -> Vec<i64> {
    let chars: Vec<char> = text.chars().collect();
    let mut numbers = vec![];
    let mut i = 0;
    while i < chars.len() {
        let negative = chars[i] == '-' && i + 1 < chars.len() && chars[i + 1].is_ascii_digit();
        if negative || chars[i].is_ascii_digit() {
            let start = i;
            i += 1;
            while i < chars.len() && chars[i].is_ascii_digit() {
                i += 1;
            }
            numbers.push(chars[start..i].iter().collect::<String>().parse().unwrap());
        } else {
            i += 1;
        }
    }
    numbers
}

type Beacon = [i64; 3];
type Rotation = [i64; 6]; // axis for x, y and z, then the sign for x, y and z

fn all_rotations() -> Vec<Rotation> {
    let mut rotations = vec![];
    let orders = [[0, 1, 2], [1, 2, 0], [2, 0, 1], [0, 2, 1], [2, 1, 0], [1, 0, 2]];
    for (i, order) in orders.iter().enumerate() {
        let order_sign = if i < 3 { 1 } else { -1 }; // the last 3 orders swap two axes, which mirrors the space
        for sign_x in [1, -1] {
            for sign_y in [1, -1] {
                for sign_z in [1, -1] {
                    if order_sign * sign_x * sign_y * sign_z == 1 {
                        // Only the ones that are not mirrored
                        rotations.push([order[0], order[1], order[2], sign_x, sign_y, sign_z]);
                    }
                }
            }
        }
    }
    rotations
}

fn rotate(beacons: &[Beacon], rotation: &Rotation) -> Vec<Beacon> {
    beacons
        .iter()
        .map(|beacon| {
            [
                beacon[rotation[0] as usize] * rotation[3],
                beacon[rotation[1] as usize] * rotation[4],
                beacon[rotation[2] as usize] * rotation[5],
            ]
        })
        .collect()
}

// If 12 beacons match, returns the position of the second scanner seen from the first one
fn find_offset(known: &[Beacon], rotated: &[Beacon]) -> Option<Beacon> {
    let mut offsets = HashMap::new();
    for first in known {
        for second in rotated {
            let offset = [first[0] - second[0], first[1] - second[1], first[2] - second[2]];
            let count = offsets.entry(offset).or_insert(0);
            *count += 1;
            if *count >= 12 {
                return Some(offset);
            }
        }
    }
    None
}

fn main() {
    let file_content = read_text();

    let mut scanners: Vec<Vec<Beacon>> = vec![];
    for line in file_content.lines() {
        if line.starts_with("---") {
            scanners.push(vec![]);
        } else if !line.is_empty() {
            let coordinates = find_numbers(line);
            scanners.last_mut().unwrap().push([coordinates[0], coordinates[1], coordinates[2]]);
        }
    }

    let rotations = all_rotations();

    // Put every scanner in the coordinates of scanner 0
    let mut positions = vec![[0, 0, 0]];
    let mut aligned = vec![scanners[0].clone()];
    let mut pending: Vec<Vec<Beacon>> = scanners[1..].to_vec();

    let mut current = 0;
    while current < aligned.len() {
        let mut i = 0;
        while i < pending.len() {
            let mut found = false;
            for rotation in &rotations {
                let rotated = rotate(&pending[i], rotation);
                if let Some(offset) = find_offset(&aligned[current], &rotated) {
                    aligned.push(rotated.iter().map(|b| [b[0] + offset[0], b[1] + offset[1], b[2] + offset[2]]).collect());
                    positions.push(offset);
                    found = true;
                    break;
                }
            }
            if found {
                pending.remove(i);
            } else {
                i += 1;
            }
        }
        current += 1;
    }

    let all_beacons: HashSet<Beacon> = aligned.iter().flatten().cloned().collect();
    let part_1_res = all_beacons.len();

    let mut part_2_res = 0;
    for first in &positions {
        for second in &positions {
            part_2_res = part_2_res.max((first[0] - second[0]).abs() + (first[1] - second[1]).abs() + (first[2] - second[2]).abs());
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
