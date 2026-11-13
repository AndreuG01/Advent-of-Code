use std::collections::HashSet;
use std::env;
use std::fs;

// Returns the accumulator and whether the program reached its end
fn run(program: &[(String, i32)]) -> (i32, bool) {
    let mut acc = 0;
    let mut pos: i32 = 0;
    let mut visited = HashSet::new();
    while (pos as usize) < program.len() && !visited.contains(&pos) {
        visited.insert(pos);
        let (operation, argument) = &program[pos as usize];
        if operation == "acc" {
            acc += argument;
        }
        pos += if operation == "jmp" { *argument } else { 1 };
    }
    (acc, pos as usize >= program.len())
}

fn main() {
    let path = env::args().nth(1).unwrap();
    let file_content = fs::read_to_string(path).unwrap();

    let program: Vec<(String, i32)> = file_content
        .lines()
        .map(|line| {
            let (operation, argument) = line.split_once(' ').unwrap();
            (operation.to_string(), argument.parse().unwrap())
        })
        .collect();

    let part_1_res = run(&program).0;
    let mut part_2_res = 0;

    // Part 2: try swapping each jmp and nop until the program ends
    for i in 0..program.len() {
        if program[i].0 == "acc" {
            continue;
        }
        let mut fixed = program.clone();
        fixed[i].0 = if program[i].0 == "jmp" { "nop".to_string() } else { "jmp".to_string() };
        let (acc, finished) = run(&fixed);
        if finished {
            part_2_res = acc;
            break;
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
