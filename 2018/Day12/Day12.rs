use std::collections::{BTreeSet, HashSet};

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn next_generation(pots: &BTreeSet<i64>, rules: &HashSet<String>) -> BTreeSet<i64> {
    let mut new_pots = BTreeSet::new();
    let (first, last) = (*pots.iter().next().unwrap(), *pots.iter().next_back().unwrap());
    for pot in first - 2..=last + 2 {
        let pattern: String = (-2..=2).map(|i| if pots.contains(&(pot + i)) { '#' } else { '.' }).collect();
        if rules.contains(&pattern) {
            new_pots.insert(pot);
        }
    }
    new_pots
}

// The plants without their position
fn shape(pots: &BTreeSet<i64>) -> Vec<i64> {
    let first = *pots.iter().next().unwrap();
    pots.iter().map(|pot| pot - first).collect()
}

fn main() {
    let file_content = read_text();
    let lines: Vec<&str> = file_content.lines().collect();
    let initial = lines[0].split(": ").nth(1).unwrap();

    // Only the rules that grow a plant matter
    let mut rules = HashSet::new();
    for line in &lines[2..] {
        let (pattern, result) = line.split_once(" => ").unwrap();
        if result == "#" {
            rules.insert(pattern.to_string());
        }
    }

    let mut pots: BTreeSet<i64> = initial.chars().enumerate().filter(|(_, pot)| *pot == '#').map(|(i, _)| i as i64).collect();
    const GENERATIONS: i64 = 50000000000;

    let mut part_1_res = 0;
    let part_2_res;
    let mut generation = 0;
    loop {
        let new_pots = next_generation(&pots, &rules);
        generation += 1;

        let total: i64 = new_pots.iter().sum();
        if generation == 20 {
            part_1_res = total;
        }

        // Once the shape stops changing it only slides sideways every generation
        if generation > 20 && shape(&new_pots) == shape(&pots) {
            let shift = new_pots.iter().next().unwrap() - pots.iter().next().unwrap();
            part_2_res = total + (GENERATIONS - generation) * shift * new_pots.len() as i64;
            break;
        }
        pots = new_pots;
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
