use std::collections::{BTreeSet, HashMap, HashSet};

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn find_group(pipes: &HashMap<i32, Vec<i32>>, start: i32) -> HashSet<i32> {
    let mut group = HashSet::from([start]);
    let mut pending = vec![start];
    while let Some(program) = pending.pop() {
        for &other in &pipes[&program] {
            if group.insert(other) {
                pending.push(other);
            }
        }
    }
    group
}

fn main() {
    let file_content = read_text();

    let mut pipes = HashMap::new();
    for line in file_content.lines() {
        // e.g. "2 <-> 0, 3, 4"
        let (program, others) = line.split_once(" <-> ").unwrap();
        let others: Vec<i32> = others.split(", ").map(|other| other.parse().unwrap()).collect();
        pipes.insert(program.parse::<i32>().unwrap(), others);
    }

    let part_1_res = find_group(&pipes, 0).len();
    let mut part_2_res = 0;

    let mut pending_programs: BTreeSet<i32> = pipes.keys().copied().collect();
    while let Some(&program) = pending_programs.iter().next() {
        for member in find_group(&pipes, program) {
            pending_programs.remove(&member);
        }
        part_2_res += 1;
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
