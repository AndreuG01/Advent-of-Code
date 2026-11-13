use std::collections::HashSet;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

// Drops one unit of sand from 500,0. Returns where it stops.
fn drop_sand(blocked: &HashSet<(i32, i32)>, max_y: i32) -> (i32, i32) {
    let (mut x, mut y) = (500, 0);
    while y < max_y {
        if !blocked.contains(&(x, y + 1)) {
            y += 1;
        } else if !blocked.contains(&(x - 1, y + 1)) {
            x -= 1;
            y += 1;
        } else if !blocked.contains(&(x + 1, y + 1)) {
            x += 1;
            y += 1;
        } else {
            break;
        }
    }
    (x, y)
}

fn main() {
    let file_content = read_text();

    let mut rocks = HashSet::new();
    let mut lowest = 0;
    for line in file_content.lines() {
        let path: Vec<(i32, i32)> = line
            .split(" -> ")
            .map(|point| {
                let (x, y) = point.split_once(',').unwrap();
                (x.parse().unwrap(), y.parse().unwrap())
            })
            .collect();
        for pair in path.windows(2) {
            for x in pair[0].0.min(pair[1].0)..=pair[0].0.max(pair[1].0) {
                for y in pair[0].1.min(pair[1].1)..=pair[0].1.max(pair[1].1) {
                    rocks.insert((x, y));
                    lowest = lowest.max(y);
                }
            }
        }
    }

    // The floor of part 2 is at lowest + 2, so sand can stop at lowest + 1
    let max_y = lowest + 1;

    // Part 1 ends with the first sand passing every rock
    let mut blocked = rocks.clone();
    let mut part_1_res = 0;
    loop {
        let sand = drop_sand(&blocked, max_y);
        if sand.1 >= max_y {
            break;
        }
        blocked.insert(sand);
        part_1_res += 1;
    }

    let mut blocked = rocks.clone();
    let mut part_2_res = 0;
    loop {
        let sand = drop_sand(&blocked, max_y);
        blocked.insert(sand);
        part_2_res += 1;
        if sand == (500, 0) {
            break;
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
