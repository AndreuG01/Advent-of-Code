use std::collections::VecDeque;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn steal_from_next(num_elves: u32) -> u32 {
    let mut elves: VecDeque<u32> = (1..=num_elves).collect();
    while elves.len() > 1 {
        elves.rotate_left(1); // the current elf goes to the back
        elves.pop_front(); // and the next one leaves
    }
    elves[0]
}

fn steal_from_across(num_elves: u32) -> u32 {
    // Two halves: the current elf is the front of left, the one across is the
    // front of right. Removing from a deque's middle would be far too slow
    let mut left: VecDeque<u32> = (1..=num_elves / 2).collect();
    let mut right: VecDeque<u32> = (num_elves / 2 + 1..=num_elves).collect();
    while let Some(current) = left.pop_front() {
        right.pop_front();
        right.push_back(current);
        // The current elf moved to the other side: balance the halves again
        if right.len() > left.len() + 1 {
            left.push_back(right.pop_front().unwrap());
        }
    }
    right[0]
}

fn main() {
    let num_elves: u32 = read_text().parse().unwrap();

    println!("Part 1 res: {}", steal_from_next(num_elves));
    println!("Part 2 res: {}", steal_from_across(num_elves));
}
