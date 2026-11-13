use std::cmp::Reverse;
use std::collections::{BTreeMap, BinaryHeap, HashMap, HashSet, VecDeque};

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

type Edges = BTreeMap<char, (i32, u32)>;

fn edges_from(grid: &[Vec<char>], start: (usize, usize)) -> Edges {
    // edges[key] = (steps to the key, doors in the way as a bit mask)
    let mut edges = BTreeMap::new();
    let mut seen = HashSet::from([start]);
    let mut queue = VecDeque::from([(start.0, start.1, 0, 0_u32)]);
    while let Some((x, y, steps, doors)) = queue.pop_front() {
        for (nx, ny) in [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)] {
            let c = grid[ny][nx];
            if c == '#' || seen.contains(&(nx, ny)) {
                continue;
            }
            seen.insert((nx, ny));
            let mut new_doors = doors;
            if c.is_ascii_uppercase() {
                new_doors |= 1 << (c as u8 - b'A');
            }
            if c.is_ascii_lowercase() {
                edges.insert(c, (steps + 1, new_doors));
            }
            queue.push_back((nx, ny, steps + 1, new_doors));
        }
    }
    edges
}

fn shortest_path(grid: &[Vec<char>]) -> i32 {
    // The robots are named by a digit, the keys by their letter
    let mut edges = HashMap::new();
    let mut robots = vec![];
    let mut all_keys = 0_u32;
    for (y, row) in grid.iter().enumerate() {
        for (x, &c) in row.iter().enumerate() {
            if c == '@' {
                let name = (b'0' + robots.len() as u8) as char;
                robots.push(name);
                edges.insert(name, edges_from(grid, (x, y)));
            } else if c.is_ascii_lowercase() {
                all_keys |= 1 << (c as u8 - b'a');
                edges.insert(c, edges_from(grid, (x, y)));
            }
        }
    }

    // Dijkstra over (where every robot is, which keys we have)
    let mut queue = BinaryHeap::from([Reverse((0, robots.clone(), 0_u32))]);
    let mut best = HashMap::from([((robots, 0_u32), 0)]);
    while let Some(Reverse((steps, places, keys))) = queue.pop() {
        if keys == all_keys {
            return steps;
        }
        if steps > best[&(places.clone(), keys)] {
            continue;
        }
        for i in 0..places.len() {
            for (&key, &(distance, doors)) in &edges[&places[i]] {
                let bit = 1 << (key as u8 - b'a');
                if keys & bit != 0 || doors & !keys != 0 {
                    continue;
                }
                let mut new_places = places.clone();
                new_places[i] = key;
                let state = (new_places.clone(), keys | bit);
                let total = steps + distance;
                if total < *best.get(&state).unwrap_or(&i32::MAX) {
                    best.insert(state, total);
                    queue.push(Reverse((total, new_places, keys | bit)));
                }
            }
        }
    }
    0
}

fn main() {
    let mut grid: Vec<Vec<char>> = read_text().lines().map(|line| line.chars().collect()).collect();
    let part_1_res = shortest_path(&grid);
    let mut part_2_res = 0;

    // Part 2 splits the entrance in four, if the 3x3 around it is open
    let mut entrances = vec![];
    for (y, row) in grid.iter().enumerate() {
        for (x, &c) in row.iter().enumerate() {
            if c == '@' {
                entrances.push((x, y));
            }
        }
    }
    let (x, y) = entrances[0];
    let open_around = (y - 1..=y + 1).map(|row| (x - 1..=x + 1).filter(|&column| grid[row][column] == '.').count()).sum::<usize>();
    if entrances.len() == 1 && open_around == 8 {
        for row in y - 1..=y + 1 {
            for column in x - 1..=x + 1 {
                grid[row][column] = if row != y && column != x { '@' } else { '#' };
            }
        }
        part_2_res = shortest_path(&grid);
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
