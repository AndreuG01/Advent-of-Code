use std::collections::{BTreeMap, HashMap, VecDeque};

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn distances_from(grid: &[Vec<char>], start: (usize, usize)) -> HashMap<(usize, usize), i32> {
    let mut steps = HashMap::from([(start, 0)]);
    let mut queue = VecDeque::from([start]);
    while let Some((x, y)) = queue.pop_front() {
        let distance = steps[&(x, y)];
        for new in [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)] {
            if grid[new.1][new.0] != '#' && !steps.contains_key(&new) {
                steps.insert(new, distance + 1);
                queue.push_back(new);
            }
        }
    }
    steps
}

fn permutations(items: &[char]) -> Vec<Vec<char>> {
    if items.len() <= 1 {
        return vec![items.to_vec()];
    }
    let mut result = vec![];
    for i in 0..items.len() {
        let mut rest = items.to_vec();
        let first = rest.remove(i);
        for mut order in permutations(&rest) {
            order.insert(0, first);
            result.push(order);
        }
    }
    result
}

fn main() {
    let file_content = read_text();

    let grid: Vec<Vec<char>> = file_content.lines().map(|line| line.chars().collect()).collect();
    let mut locations = BTreeMap::new();
    for (y, line) in grid.iter().enumerate() {
        for (x, &c) in line.iter().enumerate() {
            if c.is_ascii_digit() {
                locations.insert(c, (x, y));
            }
        }
    }

    // Walk the maze once per location, and the rest is the travelling salesman
    // problem with only a few places
    let mut distances = HashMap::new();
    for (&name, &position) in &locations {
        let steps = distances_from(&grid, position);
        for (&other, other_position) in &locations {
            distances.insert((name, other), steps[other_position]);
        }
    }

    let others: Vec<char> = locations.keys().copied().filter(|&name| name != '0').collect();
    let mut part_1_res = i32::MAX;
    let mut part_2_res = i32::MAX;
    for order in permutations(&others) {
        let mut route = vec!['0'];
        route.extend(order);
        let length: i32 = route.windows(2).map(|pair| distances[&(pair[0], pair[1])]).sum();
        part_1_res = part_1_res.min(length);
        part_2_res = part_2_res.min(length + distances[&(*route.last().unwrap(), '0')]);
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
