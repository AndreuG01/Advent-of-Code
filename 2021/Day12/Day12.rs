use std::collections::{HashMap, HashSet};

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

type Graph<'a> = HashMap<&'a str, Vec<&'a str>>;

// Depth first search. visited_small has the small caves of the current path.
fn count_paths<'a>(node: &str, graph: &Graph<'a>, visited_small: &mut HashSet<&'a str>, can_repeat: bool) -> i32 {
    if node == "end" {
        return 1;
    }

    let mut paths = 0;
    for child in &graph[node] {
        if *child == "start" {
            continue;
        }
        if child.chars().all(|c| c.is_uppercase()) {
            paths += count_paths(child, graph, visited_small, can_repeat);
        } else if !visited_small.contains(child) {
            visited_small.insert(child);
            paths += count_paths(child, graph, visited_small, can_repeat);
            visited_small.remove(child);
        } else if can_repeat {
            // Second visit to this small cave: it stays in visited_small and no more repeats are allowed
            paths += count_paths(child, graph, visited_small, false);
        }
    }
    paths
}

fn main() {
    let file_content = read_text();

    let mut graph: Graph = HashMap::new();
    for line in file_content.lines() {
        let (first, second) = line.split_once('-').unwrap();
        graph.entry(first).or_default().push(second);
        graph.entry(second).or_default().push(first);
    }

    let part_1_res = count_paths("start", &graph, &mut HashSet::new(), false);
    let part_2_res = count_paths("start", &graph, &mut HashSet::new(), true);

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
