use std::collections::{HashMap, VecDeque};

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn is_open(x: i32, y: i32, favourite: i32) -> bool {
    let number = x * x + 3 * x + 2 * x * y + y + y * y + favourite;
    number.count_ones() % 2 == 0
}

fn main() {
    let favourite: i32 = read_text().parse().unwrap();

    let mut part_1_res = 0;

    // The example walks to another place
    let target = if input_path().contains("example") { (7, 4) } else { (31, 39) };

    let mut steps = HashMap::from([((1, 1), 0)]);
    let mut queue = VecDeque::from([(1, 1)]);
    while let Some((x, y)) = queue.pop_front() {
        let distance = steps[&(x, y)];
        if (x, y) == target {
            part_1_res = distance;
        }
        // Stop once the target is found and every place within 50 steps is seen
        if part_1_res != 0 && distance > 50 {
            break;
        }
        for new in [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)] {
            if new.0 >= 0 && new.1 >= 0 && !steps.contains_key(&new) && is_open(new.0, new.1, favourite) {
                steps.insert(new, distance + 1);
                queue.push_back(new);
            }
        }
    }

    let part_2_res = steps.values().filter(|&&distance| distance <= 50).count();

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
