use std::collections::HashMap;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

struct Cave {
    dist: Vec<Vec<i32>>,
    useful: Vec<usize>, // the valves with flow
    flows: Vec<i32>,
}

// Tries every order of opening valves, keeping the best pressure for each set of opened valves
fn search(cave: &Cave, valve: usize, time_left: i32, opened: u32, pressure: i32, best: &mut HashMap<u32, i32>) {
    let entry = best.entry(opened).or_insert(0);
    *entry = (*entry).max(pressure);
    for (i, target) in cave.useful.iter().enumerate() {
        if opened & (1 << i) != 0 {
            continue;
        }
        let remaining = time_left - cave.dist[valve][*target] - 1;
        if remaining <= 0 {
            continue;
        }
        search(cave, *target, remaining, opened | (1 << i), pressure + remaining * cave.flows[*target], best);
    }
}

fn main() {
    let file_content = read_text();

    let mut index = HashMap::new();
    let mut flows = vec![];
    let mut tunnels: Vec<Vec<String>> = vec![];
    for line in file_content.lines() {
        // "Valve AA has flow rate=0; tunnels lead to valves DD, II, BB"
        let words: Vec<&str> = line.split(' ').collect();
        index.insert(words[1].to_string(), flows.len());
        flows.push(words[4].trim_start_matches("rate=").trim_end_matches(';').parse::<i32>().unwrap());
        tunnels.push(words[9..].iter().map(|name| name.trim_end_matches(',').to_string()).collect());
    }

    // Floyd-Warshall: time from every valve to every other one
    let n = flows.len();
    let mut dist = vec![vec![1000000; n]; n];
    for i in 0..n {
        dist[i][i] = 0;
        for name in &tunnels[i] {
            dist[i][index[name]] = 1;
        }
    }
    for k in 0..n {
        for i in 0..n {
            for j in 0..n {
                dist[i][j] = dist[i][j].min(dist[i][k] + dist[k][j]);
            }
        }
    }

    let useful: Vec<usize> = (0..n).filter(|i| flows[*i] > 0).collect();
    let cave = Cave { dist, useful, flows };
    let start = index["AA"];

    let mut best_alone = HashMap::new();
    search(&cave, start, 30, 0, 0, &mut best_alone);
    let part_1_res = best_alone.values().max().unwrap();

    // Part 2: you and the elephant open different valves, so look for two sets with nothing in common
    let mut best_pair = HashMap::new();
    search(&cave, start, 26, 0, 0, &mut best_pair);
    let options: Vec<(u32, i32)> = best_pair.into_iter().collect();
    let mut part_2_res = 0;
    for i in 0..options.len() {
        for j in i..options.len() {
            if options[i].0 & options[j].0 == 0 {
                part_2_res = part_2_res.max(options[i].1 + options[j].1);
            }
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
