use std::collections::{BTreeMap, BTreeSet, HashMap, HashSet, VecDeque};

type Graph<'a> = BTreeMap<&'a str, BTreeSet<&'a str>>;

// Shortest path that respects the wires already used in that direction
fn find_path<'a>(graph: &Graph<'a>, source: &'a str, target: &str, used: &HashSet<(&'a str, &'a str)>) -> HashMap<&'a str, Option<&'a str>> {
    let mut previous = HashMap::from([(source, None)]);
    let mut queue = VecDeque::from([source]);
    while let Some(curr) = queue.pop_front() {
        if curr == target {
            break;
        }
        for neighbour in &graph[curr] {
            if !previous.contains_key(neighbour) && !used.contains(&(curr, *neighbour)) {
                previous.insert(*neighbour, Some(curr));
                queue.push_back(*neighbour);
            }
        }
    }
    previous
}

// Maximum flow with wires of capacity 1. If only 3 paths exist, source and target
// are on different sides of the cut, and the last search can only see the group
// of the source
fn group_size<'a>(graph: &Graph<'a>, source: &'a str, target: &'a str) -> Option<usize> {
    let mut used = HashSet::new();
    for _ in 0..3 {
        let previous = find_path(graph, source, target, &used);
        let mut curr = target;
        while let Some(before) = previous[curr] {
            // Going back cancels the flow
            if !used.remove(&(curr, before)) {
                used.insert((before, curr));
            }
            curr = before;
        }
    }

    let reached = find_path(graph, source, target, &used);
    if reached.contains_key(target) { None } else { Some(reached.len()) }
}

fn main() {
    let path = std::env::args().nth(1).unwrap();
    let file_content = std::fs::read_to_string(path).unwrap();

    let mut graph: Graph = BTreeMap::new();
    for line in file_content.lines() {
        let (name, others) = line.split_once(": ").unwrap();
        for other in others.split(' ') {
            graph.entry(name).or_default().insert(other);
            graph.entry(other).or_default().insert(name);
        }
    }

    let part_2_res = 0;
    let mut part_1_res = 0;

    let names: Vec<&str> = graph.keys().copied().collect();
    for target in &names[1..] {
        if let Some(size) = group_size(&graph, names[0], target) {
            part_1_res = size * (names.len() - size);
            break;
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
