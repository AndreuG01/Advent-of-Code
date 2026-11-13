use std::collections::{BTreeMap, BTreeSet};

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

// Every integer in a line, with its sign when it has one
fn numbers_in(line: &str) -> Vec<i64> {
    let chars: Vec<char> = line.chars().collect();
    let mut numbers = vec![];
    let mut i = 0;
    while i < chars.len() {
        let negative = chars[i] == '-' && i + 1 < chars.len() && chars[i + 1].is_ascii_digit();
        if chars[i].is_ascii_digit() || negative {
            let mut end = i + negative as usize;
            let mut value = 0i64;
            while end < chars.len() && chars[end].is_ascii_digit() {
                value = value * 10 + chars[end].to_digit(10).unwrap() as i64;
                end += 1;
            }
            numbers.push(if negative { -value } else { value });
            i = end;
        } else {
            i += 1;
        }
    }
    numbers
}

fn operate(name: &str, r: &[i64], a: i64, b: i64) -> i64 {
    let (ra, rb) = (a as usize, b as usize);
    match name {
        "addr" => r[ra] + r[rb],
        "addi" => r[ra] + b,
        "mulr" => r[ra] * r[rb],
        "muli" => r[ra] * b,
        "banr" => r[ra] & r[rb],
        "bani" => r[ra] & b,
        "borr" => r[ra] | r[rb],
        "bori" => r[ra] | b,
        "setr" => r[ra],
        "seti" => a,
        "gtir" => (a > r[rb]) as i64,
        "gtri" => (r[ra] > b) as i64,
        "gtrr" => (r[ra] > r[rb]) as i64,
        "eqir" => (a == r[rb]) as i64,
        "eqri" => (r[ra] == b) as i64,
        _ => (r[ra] == r[rb]) as i64, // eqrr
    }
}

const NAMES: [&str; 16] = ["addr", "addi", "mulr", "muli", "banr", "bani", "borr", "bori", "setr", "seti", "gtir", "gtri", "gtrr", "eqir", "eqri", "eqrr"];

fn run(name: &str, registers: &[i64], a: i64, b: i64, c: i64) -> Vec<i64> {
    let mut result = registers.to_vec();
    result[c as usize] = operate(name, registers, a, b);
    result
}

fn main() {
    let file_content = read_text();

    // The samples and the test program are separated by a few empty lines
    let parts: Vec<&str> = file_content.split("\n\n\n\n").collect();
    let samples: Vec<&str> = parts[0].split("\n\n").collect();

    // possible[opcode] = the operations that fit every sample seen with that opcode
    let mut part_1_res = 0;
    let mut possible: BTreeMap<i64, BTreeSet<&str>> = BTreeMap::new();
    for sample in samples {
        let numbers = numbers_in(sample);
        let (before, instruction, after) = (&numbers[..4], &numbers[4..8], &numbers[8..]);
        let (opcode, a, b, c) = (instruction[0], instruction[1], instruction[2], instruction[3]);

        let matching: BTreeSet<&str> = NAMES.iter().copied().filter(|name| run(name, before, a, b, c) == after).collect();
        if matching.len() >= 3 {
            part_1_res += 1;
        }
        let names = possible.entry(opcode).or_insert(NAMES.iter().copied().collect());
        *names = names.intersection(&matching).copied().collect();
    }

    // An opcode with a single option takes that option away from the others
    let mut opcodes = BTreeMap::new();
    while let Some(&opcode) = possible.iter().find(|(_, names)| names.len() == 1).map(|(opcode, _)| opcode) {
        let name = *possible.remove(&opcode).unwrap().iter().next().unwrap();
        opcodes.insert(opcode, name);
        for names in possible.values_mut() {
            names.remove(name);
        }
    }

    let mut registers = vec![0, 0, 0, 0];
    if parts.len() > 1 {
        for line in parts[1].lines() {
            let numbers = numbers_in(line);
            registers = run(opcodes[&numbers[0]], &registers, numbers[1], numbers[2], numbers[3]);
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", registers[0]);
}
