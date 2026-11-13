use std::collections::HashMap;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn main() {
    let file_content = read_text();
    let mut banks: Vec<i32> = file_content.split_whitespace().map(|value| value.parse().unwrap()).collect();

    let mut part_1_res = 0;

    // seen[configuration] = cycle in which it first appeared
    let mut seen: HashMap<Vec<i32>, i32> = HashMap::new();
    while !seen.contains_key(&banks) {
        seen.insert(banks.clone(), part_1_res);
        let blocks = *banks.iter().max().unwrap();
        let mut position = banks.iter().position(|&bank| bank == blocks).unwrap(); // lowest bank on ties
        banks[position] = 0;
        for _ in 0..blocks {
            position = (position + 1) % banks.len();
            banks[position] += 1;
        }
        part_1_res += 1;
    }
    let part_2_res = part_1_res - seen[&banks];

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
