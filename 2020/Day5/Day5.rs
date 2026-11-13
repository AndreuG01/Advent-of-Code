use std::collections::BTreeSet;
use std::env;
use std::fs;

fn seat_id(boarding_pass: &str) -> i32 {
    // Each letter halves the range, so the pass is just a binary number
    // and row * 8 + column is that same number
    let mut res = 0;
    for c in boarding_pass.chars() {
        res = res * 2 + if c == 'B' || c == 'R' { 1 } else { 0 };
    }
    res
}

fn main() {
    let path = env::args().nth(1).unwrap();
    let file_content = fs::read_to_string(path).unwrap();
    let seats: BTreeSet<i32> = file_content.lines().map(seat_id).collect();

    let lowest = *seats.iter().next().unwrap();
    let part_1_res = *seats.iter().next_back().unwrap();
    let mut part_2_res = 0;

    for seat in lowest..part_1_res {
        if !seats.contains(&seat) && seats.contains(&(seat - 1)) && seats.contains(&(seat + 1)) {
            part_2_res = seat;
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
