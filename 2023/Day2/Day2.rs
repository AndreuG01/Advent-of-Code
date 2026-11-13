use std::collections::HashMap;

fn main() {
    let path = std::env::args().nth(1).unwrap();
    let file_content = std::fs::read_to_string(path).unwrap();
    let max_balls = HashMap::from([("red", 12), ("green", 13), ("blue", 14)]);

    let mut part_1_res = 0;
    let mut part_2_res = 0;

    for line in file_content.lines() {
        let (game, sets) = line.split_once(':').unwrap();
        let game_id: u64 = game["Game ".len()..].parse().unwrap();

        let mut most: HashMap<&str, u64> = HashMap::new();
        let mut valid = true;
        for items in sets.split(|c| c == ';' || c == ',') {
            let (num_balls, color) = items.trim().split_once(' ').unwrap();
            let num_balls: u64 = num_balls.parse().unwrap();
            let entry = most.entry(color).or_insert(0);
            *entry = num_balls.max(*entry);
            if num_balls > max_balls[color] {
                valid = false;
            }
        }

        if valid {
            part_1_res += game_id;
        }
        part_2_res += most["blue"] * most["green"] * most["red"];
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
