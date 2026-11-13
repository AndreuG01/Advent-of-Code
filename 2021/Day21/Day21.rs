use std::collections::HashMap;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

// How many of the 27 ways of rolling three times give each total, starting at total 3
const ROLL_WAYS: [u64; 7] = [1, 3, 6, 7, 6, 3, 1];

type Cache = HashMap<(u32, u32, u32, u32), (u64, u64)>;

// Returns the universes won by (the player about to move, the other player)
fn count_wins(position: u32, score: u32, other_position: u32, other_score: u32, cache: &mut Cache) -> (u64, u64) {
    let key = (position, score, other_position, other_score);
    if let Some(wins) = cache.get(&key) {
        return *wins;
    }

    let (mut wins, mut other_wins) = (0, 0);
    for (i, ways) in ROLL_WAYS.iter().enumerate() {
        let new_position = (position + i as u32 + 3) % 10;
        let new_score = score + new_position + 1;
        if new_score >= 21 {
            wins += ways;
        } else {
            let (next_other, next_wins) = count_wins(other_position, other_score, new_position, new_score, cache);
            wins += ways * next_wins;
            other_wins += ways * next_other;
        }
    }
    cache.insert(key, (wins, other_wins));
    (wins, other_wins)
}

fn main() {
    let file_content = read_text();

    // From 0 to 9, so it can wrap with %
    let start: Vec<u32> = file_content.lines().map(|line| line.split(": ").nth(1).unwrap().parse::<u32>().unwrap() - 1).collect();

    let mut positions = start.clone();
    let mut scores = [0, 0];
    let mut rolls = 0;
    let mut player = 0;
    let part_1_res;
    loop {
        let mut total = 0;
        for _ in 0..3 {
            total += rolls % 100 + 1;
            rolls += 1;
        }
        positions[player] = (positions[player] + total) % 10;
        scores[player] += positions[player] + 1;
        if scores[player] >= 1000 {
            part_1_res = scores[1 - player] * rolls;
            break;
        }
        player = 1 - player;
    }

    let (wins, other_wins) = count_wins(start[0], 0, start[1], 0, &mut HashMap::new());
    let part_2_res = wins.max(other_wins);

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
