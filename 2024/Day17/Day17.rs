fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn combo(operand: i64, a: i64, b: i64, c: i64) -> i64 {
    match operand {
        4 => a,
        5 => b,
        6 => c,
        _ => operand,
    }
}

fn divide(a: i64, shift: i64) -> i64 {
    if shift >= 63 { 0 } else { a >> shift }
}

fn run(program: &[i64], mut register_a: i64, mut register_b: i64, mut register_c: i64) -> Vec<i64> {
    let mut instruction_counter = 0;
    let mut outputs = vec![];
    while instruction_counter < program.len() {
        let opcode = program[instruction_counter];
        let operand = program[instruction_counter + 1];
        let value = combo(operand, register_a, register_b, register_c);
        match opcode {
            0 => register_a = divide(register_a, value),
            1 => register_b ^= operand,
            2 => register_b = value % 8,
            3 => {
                if register_a != 0 {
                    instruction_counter = operand as usize;
                    continue;
                }
            }
            4 => register_b ^= register_c,
            5 => outputs.push(value % 8),
            6 => register_b = divide(register_a, value),
            _ => register_c = divide(register_a, value),
        }
        instruction_counter += 2;
    }
    outputs
}

fn main() {
    let file_content = read_text();
    let lines: Vec<&str> = file_content.lines().collect();

    let register_of = |line: &str| -> i64 { line.split_once(": ").unwrap().1.parse().unwrap() };
    let register_a = register_of(lines[0]);
    let register_b = register_of(lines[1]);
    let register_c = register_of(lines[2]);
    let program: Vec<i64> = lines[4].split_once(": ").unwrap().1.split(',').map(|num| num.parse().unwrap()).collect();

    let outputs = run(&program, register_a, register_b, register_c);
    let part_1_res: Vec<String> = outputs.iter().map(|val| val.to_string()).collect();
    println!("Part 1 res: {}", part_1_res.join(","));

    // Part 2: the program is a loop that outputs one value and then divides A by
    // 8 (adv 3) until A is 0. So the last output only depends on the highest 3
    // bits of A, the one before it on the next 3 bits, and so on. Build A from
    // the end of the program backwards, 3 bits at a time, keeping every value
    // whose output matches the tail of the program seen so far.
    let mut candidates = vec![0];
    for i in (0..program.len()).rev() {
        let mut next_candidates = vec![];
        for &candidate in &candidates {
            for bits in 0..8 {
                if run(&program, candidate * 8 + bits, register_b, register_c) == program[i..] {
                    next_candidates.push(candidate * 8 + bits);
                }
            }
        }
        candidates = next_candidates;
    }

    match candidates.iter().filter(|&&a| a > 0).min() {
        Some(part_2_res) => println!("Part 2 res: {}", part_2_res),
        None => println!("Part 2: no value of A makes this program output itself"),
    }
}
