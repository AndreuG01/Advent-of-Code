use std::collections::HashMap;
use std::env;
use std::fs;

fn main() {
    let path = env::args().nth(1).unwrap();
    let file_content = fs::read_to_string(path).unwrap();

    let mut adapters: Vec<i64> = file_content.lines().map(|line| line.parse().unwrap()).collect();
    adapters.push(0); // the outlet
    adapters.sort();
    adapters.push(adapters[adapters.len() - 1] + 3); // the device

    let differences: Vec<i64> = adapters.windows(2).map(|pair| pair[1] - pair[0]).collect();
    let ones = differences.iter().filter(|&&val| val == 1).count();
    let threes = differences.iter().filter(|&&val| val == 3).count();
    let part_1_res = ones * threes;

    // Part 2: the ways to reach an adapter are the sum of the ways to reach
    // the adapters up to 3 jolts below it
    let mut ways: HashMap<i64, i64> = HashMap::new();
    ways.insert(0, 1);
    for &adapter in &adapters[1..] {
        let total = (1..=3).map(|step| ways.get(&(adapter - step)).copied().unwrap_or(0)).sum();
        ways.insert(adapter, total);
    }
    let part_2_res = ways[&adapters[adapters.len() - 1]];

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
