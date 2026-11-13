use std::cmp::Reverse;
use std::collections::{BinaryHeap, HashMap};

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

const HALLWAY: usize = 11;
const ROOM_COLUMNS: [usize; 4] = [2, 4, 6, 8];
const STEP_ENERGY: [u32; 4] = [1, 10, 100, 1000];

fn hallway_clear(burrow: &[u8], start: usize, end: usize) -> bool {
    // start itself is not checked, as the amphipod moving can be there
    if start < end {
        (start + 1..=end).all(|i| burrow[i] == b'.')
    } else {
        (end..start).all(|i| burrow[i] == b'.')
    }
}

fn swapped(burrow: &[u8], first: usize, second: usize) -> Vec<u8> {
    let mut chars = burrow.to_vec();
    chars.swap(first, second);
    chars
}

// The burrow is the 11 hallway positions and then each room from top to bottom
fn next_moves(burrow: &[u8], energy: u32, depth: usize) -> Vec<(u32, Vec<u8>)> {
    let mut moves = vec![];

    // From the hallway into its room, only if the room has no strangers
    for position in 0..HALLWAY {
        let amphipod = burrow[position];
        if amphipod == b'.' {
            continue;
        }
        let room = (amphipod - b'A') as usize;
        let room_start = HALLWAY + room * depth;
        let room_content = &burrow[room_start..room_start + depth];
        if room_content.iter().any(|c| *c != b'.' && *c != amphipod) || !hallway_clear(burrow, position, ROOM_COLUMNS[room]) {
            continue;
        }
        let spot = room_content.iter().rposition(|c| *c == b'.').unwrap();
        let steps = position.abs_diff(ROOM_COLUMNS[room]) + spot + 1;
        moves.push((energy + steps as u32 * STEP_ENERGY[room], swapped(burrow, position, room_start + spot)));
    }

    // From the top of a room to the hallway, unless everybody there is already home
    for room in 0..4 {
        let room_start = HALLWAY + room * depth;
        let room_content = &burrow[room_start..room_start + depth];
        let home = b'A' + room as u8;
        if room_content.iter().all(|c| *c == b'.' || *c == home) {
            continue;
        }
        let top = room_content.iter().position(|c| *c != b'.').unwrap();
        let amphipod = room_content[top];
        for position in 0..HALLWAY {
            if ROOM_COLUMNS.contains(&position) || burrow[ROOM_COLUMNS[room]] != b'.' || !hallway_clear(burrow, ROOM_COLUMNS[room], position) {
                continue;
            }
            let steps = position.abs_diff(ROOM_COLUMNS[room]) + top + 1;
            moves.push((energy + steps as u32 * STEP_ENERGY[(amphipod - b'A') as usize], swapped(burrow, room_start + top, position)));
        }
    }
    moves
}

// Dijkstra: always continue from the burrow that has spent the least energy so far
fn least_energy(rows: &[&str]) -> u32 {
    let depth = rows.len();
    let mut start = vec![b'.'; HALLWAY];
    let mut goal = vec![b'.'; HALLWAY];
    for room in 0..4 {
        for row in rows {
            start.push(row.as_bytes()[3 + 2 * room]);
            goal.push(b'A' + room as u8);
        }
    }

    let mut best_energy = HashMap::from([(start.clone(), 0)]);
    let mut queue = BinaryHeap::from([Reverse((0, start))]);
    while let Some(Reverse((energy, burrow))) = queue.pop() {
        if burrow == goal {
            return energy;
        }
        if energy > best_energy[&burrow] {
            continue;
        }
        for (next_energy, next_burrow) in next_moves(&burrow, energy, depth) {
            if next_energy < *best_energy.get(&next_burrow).unwrap_or(&u32::MAX) {
                best_energy.insert(next_burrow.clone(), next_energy);
                queue.push(Reverse((next_energy, next_burrow)));
            }
        }
    }
    panic!("No solution");
}

fn main() {
    let file_content = read_text();

    let rows: Vec<&str> = file_content.lines().filter(|line| line.chars().filter(|c| "ABCD".contains(*c)).count() == 4).collect();

    let part_1_res = least_energy(&rows);
    // The two folded lines of the diagram go between the two rows of the input
    let part_2_res = least_energy(&[rows[0], "  #D#C#B#A#", "  #D#B#A#C#", rows[1]]);

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
