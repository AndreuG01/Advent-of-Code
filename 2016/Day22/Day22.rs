use std::collections::{HashMap, HashSet, VecDeque};

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn numbers_in(line: &str) -> Vec<i32> {
    line.split(|c: char| !c.is_ascii_digit()).filter(|part| !part.is_empty()).map(|part| part.parse().unwrap()).collect()
}

fn main() {
    let file_content = read_text();

    let mut part_1_res = 0;
    let mut part_2_res = 0;

    // nodes[(x, y)] = (size, used)
    let mut nodes = HashMap::new();
    for line in file_content.lines() {
        if line.starts_with("/dev") {
            // e.g. "/dev/grid/node-x0-y0   10T    8T     2T   80%"
            let numbers = numbers_in(line);
            nodes.insert((numbers[0], numbers[1]), (numbers[2], numbers[3]));
        }
    }

    for (a, &(_, used_a)) in &nodes {
        for (b, &(size_b, used_b)) in &nodes {
            if a != b && used_a != 0 && used_a <= size_b - used_b {
                part_1_res += 1;
            }
        }
    }

    // Part 2: there's only one empty node, and data can only move into it, so moving
    // data is the same as moving the hole. Nodes with more data than the hole's size
    // never fit anywhere: they are walls
    let empty = *nodes.iter().find(|(_, node)| node.1 == 0).unwrap().0;
    let hole_size = nodes[&empty].0;
    let goal = (nodes.keys().filter(|position| position.1 == 0).map(|position| position.0).max().unwrap(), 0);

    let mut seen = HashSet::from([(empty, goal)]);
    let mut queue = VecDeque::from([(empty, goal, 0)]);
    while let Some(((x, y), data, steps)) = queue.pop_front() {
        if data == (0, 0) {
            part_2_res = steps;
            break;
        }
        for new in [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)] {
            if nodes.get(&new).is_some_and(|node| node.1 <= hole_size) {
                // The data of new goes to the hole: if it's the goal data, it moves too
                let new_data = if new == data { (x, y) } else { data };
                if seen.insert((new, new_data)) {
                    queue.push_back((new, new_data, steps + 1));
                }
            }
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
