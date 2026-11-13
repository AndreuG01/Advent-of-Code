use std::collections::VecDeque;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn high_score(num_players: usize, last_marble: usize) -> usize {
    // The current marble is always at the right end of the deque
    let mut circle = VecDeque::from([0]);
    let mut scores = vec![0; num_players];
    for marble in 1..=last_marble {
        if marble % 23 == 0 {
            circle.rotate_right(7);
            scores[marble % num_players] += marble + circle.pop_back().unwrap();
            circle.rotate_left(1);
        } else {
            circle.rotate_left(1);
            circle.push_back(marble);
        }
    }
    *scores.iter().max().unwrap()
}

fn main() {
    let file_content = read_text();
    // e.g. "10 players; last marble is worth 1618 points"
    let words: Vec<&str> = file_content.split(' ').collect();
    let num_players: usize = words[0].parse().unwrap();
    let last_marble: usize = words[6].parse().unwrap();

    println!("Part 1 res: {}", high_score(num_players, last_marble));
    println!("Part 2 res: {}", high_score(num_players, last_marble * 100));
}
