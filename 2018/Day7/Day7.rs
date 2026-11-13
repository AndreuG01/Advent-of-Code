use std::collections::{BTreeMap, BTreeSet};

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn available(steps: &BTreeSet<char>, requirements: &BTreeMap<char, BTreeSet<char>>, done: &BTreeSet<char>, started: &BTreeSet<char>) -> Vec<char> {
    steps
        .iter()
        .filter(|step| !started.contains(step))
        .filter(|step| requirements.get(step).map_or(true, |needed| needed.is_subset(done)))
        .copied()
        .collect()
}

fn main() {
    let file_content = read_text();

    // requirements[step] = the steps that must finish before it
    let mut requirements: BTreeMap<char, BTreeSet<char>> = BTreeMap::new();
    let mut steps = BTreeSet::new();
    for line in file_content.lines() {
        let words: Vec<&str> = line.split(' ').collect();
        let before = words[1].chars().next().unwrap();
        let after = words[7].chars().next().unwrap();
        requirements.entry(after).or_default().insert(before);
        steps.insert(before);
        steps.insert(after);
    }

    let mut order = String::new();
    let mut placed = BTreeSet::new();
    while order.len() < steps.len() {
        let next = available(&steps, &requirements, &placed, &placed)[0];
        order.push(next);
        placed.insert(next);
    }

    // The example has fewer workers and shorter steps than the real input
    let (workers, base_time) = if input_path().contains("example") { (2, 0) } else { (5, 60) };

    let mut done = BTreeSet::new();
    let mut started = BTreeSet::new();
    let mut running: BTreeMap<char, i32> = BTreeMap::new(); // step -> second it ends
    let mut second = 0;
    while done.len() < steps.len() {
        for step in available(&steps, &requirements, &done, &started) {
            if running.len() < workers {
                running.insert(step, second + base_time + step as i32 - 'A' as i32 + 1);
                started.insert(step);
            }
        }

        // Jump to the moment the next step ends
        second = *running.values().min().unwrap();
        let finished: Vec<char> = running.iter().filter(|(_, &end)| end == second).map(|(&step, _)| step).collect();
        for step in finished {
            running.remove(&step);
            done.insert(step);
        }
    }

    println!("Part 1 res: {}", order);
    println!("Part 2 res: {}", second);
}
