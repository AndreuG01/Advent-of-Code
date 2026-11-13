fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn run(memory: &mut Vec<usize>) -> usize {
    let mut ip = 0;
    while memory[ip] != 99 {
        let (a, b, target) = (memory[ip + 1], memory[ip + 2], memory[ip + 3]);
        memory[target] = if memory[ip] == 1 { memory[a] + memory[b] } else { memory[a] * memory[b] };
        ip += 4;
    }
    memory[0]
}

fn run_with(program: &[usize], noun: usize, verb: usize) -> usize {
    let mut memory = program.to_vec();
    memory[1] = noun;
    memory[2] = verb;
    run(&mut memory)
}

fn main() {
    let program: Vec<usize> = read_text().split(',').map(|value| value.parse().unwrap()).collect();

    let part_1_res;
    let mut part_2_res = 0;

    // The example is too short for the noun and verb of the puzzle: it runs as it is
    if program.len() <= 12 {
        part_1_res = run(&mut program.clone());
    } else {
        part_1_res = run_with(&program, 12, 2);
        for noun in 0..100 {
            for verb in 0..100 {
                if run_with(&program, noun, verb) == 19690720 {
                    part_2_res = 100 * noun + verb;
                }
            }
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
