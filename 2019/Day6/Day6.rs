use std::collections::{HashMap, HashSet};

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn path_to_com(parents: &HashMap<String, String>, name: &str) -> Vec<String> {
    let mut path = vec![];
    let mut name = name.to_string();
    while let Some(parent) = parents.get(&name) {
        name = parent.clone();
        path.push(name.clone());
    }
    path
}

fn main() {
    // parents[x] = the object that x orbits
    let mut parents = HashMap::new();
    for line in read_text().lines() {
        let (center, satellite) = line.split_once(')').unwrap();
        parents.insert(satellite.to_string(), center.to_string());
    }

    let part_1_res: usize = parents.keys().map(|name| path_to_com(&parents, name).len()).sum();

    // The transfers go up to the first common object and back down
    let mut part_2_res = 0;
    if parents.contains_key("YOU") && parents.contains_key("SAN") {
        let you: HashSet<String> = path_to_com(&parents, "YOU").into_iter().collect();
        let santa: HashSet<String> = path_to_com(&parents, "SAN").into_iter().collect();
        part_2_res = you.symmetric_difference(&santa).count();
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
