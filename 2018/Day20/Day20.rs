use std::collections::HashMap;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn main() {
    let file_content = read_text();

    // Walk the regex once. distances[room] = fewest doors from the start
    let mut distances = HashMap::from([((0, 0), 0)]);
    let mut positions = vec![]; // where each open group started
    let (mut x, mut y) = (0, 0);
    for c in file_content[1..file_content.len() - 1].chars() {
        match c {
            '(' => positions.push((x, y)),
            ')' => (x, y) = positions.pop().unwrap(),
            '|' => (x, y) = *positions.last().unwrap(),
            _ => {
                let doors = distances[&(x, y)] + 1;
                let (dx, dy) = match c {
                    'N' => (0, -1),
                    'S' => (0, 1),
                    'E' => (1, 0),
                    _ => (-1, 0),
                };
                x += dx;
                y += dy;
                let room = distances.entry((x, y)).or_insert(doors);
                *room = doors.min(*room);
            }
        }
    }

    let part_1_res = distances.values().max().unwrap();
    let part_2_res = distances.values().filter(|&&doors| doors >= 1000).count();

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
