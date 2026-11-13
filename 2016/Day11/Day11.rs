use std::collections::{BTreeMap, HashSet, VecDeque};

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

type Pairs = Vec<(usize, usize)>; // the floors of each generator and its microchip

fn is_safe(pairs: &Pairs) -> bool {
    // A chip away from its generator is fried if any other generator is there
    pairs.iter().all(|&(generator, chip)| generator == chip || !pairs.iter().any(|other| other.0 == chip))
}

fn min_steps(pairs: &Pairs, num_floors: usize) -> i32 {
    // Elements are interchangeable, so the state only keeps the sorted pairs of
    // floors: this is what makes the search small enough
    let mut start = pairs.clone();
    start.sort();
    let goal = (num_floors - 1, vec![(num_floors - 1, num_floors - 1); pairs.len()]);

    let mut seen = HashSet::from([(0, start.clone())]);
    let mut queue = VecDeque::from([(0, start, 0)]);
    while let Some((elevator, current, steps)) = queue.pop_front() {
        if elevator == goal.0 && current == goal.1 {
            return steps;
        }

        // Items on this floor, as (index of the pair, 0 for generator or 1 for chip)
        let mut items = vec![];
        for (i, pair) in current.iter().enumerate() {
            if pair.0 == elevator {
                items.push((i, 0));
            }
            if pair.1 == elevator {
                items.push((i, 1));
            }
        }

        for new_floor in [elevator as i32 - 1, elevator as i32 + 1] {
            if new_floor < 0 || new_floor >= num_floors as i32 {
                continue;
            }
            let new_floor = new_floor as usize;
            for a in 0..items.len() {
                for b in a..items.len() {
                    // a == b carries a single item
                    let mut new_pairs = current.clone();
                    for (i, kind) in [items[a], items[b]] {
                        if kind == 0 {
                            new_pairs[i].0 = new_floor;
                        } else {
                            new_pairs[i].1 = new_floor;
                        }
                    }
                    new_pairs.sort();
                    if is_safe(&new_pairs) && seen.insert((new_floor, new_pairs.clone())) {
                        queue.push_back((new_floor, new_pairs, steps + 1));
                    }
                }
            }
        }
    }
    -1
}

fn main() {
    let file_content = read_text();
    let lines: Vec<&str> = file_content.lines().collect();
    let num_floors = lines.len();

    let mut elements: BTreeMap<String, (usize, usize)> = BTreeMap::new();
    for (floor, line) in lines.iter().enumerate() {
        let words: Vec<&str> = line.split(' ').collect();
        for i in 0..words.len() {
            if i > 0 && words[i].starts_with("generator") {
                elements.entry(words[i - 1].to_string()).or_default().0 = floor;
            }
            if let Some((element, _)) = words[i].split_once("-compatible") {
                elements.entry(element.to_string()).or_default().1 = floor;
            }
        }
    }

    let mut pairs: Pairs = elements.values().copied().collect();
    let part_1_res = min_steps(&pairs, num_floors);
    // Part 2: two more elements, with generator and chip on the first floor
    pairs.push((0, 0));
    pairs.push((0, 0));
    let part_2_res = min_steps(&pairs, num_floors);

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
