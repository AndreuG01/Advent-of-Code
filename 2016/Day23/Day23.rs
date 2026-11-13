fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn register(operand: &str) -> Option<usize> {
    match operand {
        "a" => Some(0),
        "b" => Some(1),
        "c" => Some(2),
        "d" => Some(3),
        _ => None,
    }
}

fn value(registers: &[i64; 4], operand: &str) -> i64 {
    match register(operand) {
        Some(index) => registers[index],
        None => operand.parse().unwrap(),
    }
}

fn is_add_loop(program: &[Vec<String>], i: usize) -> bool {
    // "inc x, dec y, jnz y -2" adds y to x one by one
    if i + 2 >= program.len() {
        return false;
    }
    let (first, second, third) = (&program[i], &program[i + 1], &program[i + 2]);
    first[0] == "inc" && second[0] == "dec" && third[0] == "jnz" && third[1] == second[1] && third[2] == "-2"
}

fn parse_program(text: &str) -> Vec<Vec<String>> {
    text.lines().map(|line| line.split(' ').map(String::from).collect()).collect()
}

fn is_multiply_loop(program: &[Vec<String>], i: usize) -> bool {
    // "cpy b c, inc a, dec c, jnz c -2, dec d, jnz d -5" adds b to a, d times
    if i + 5 >= program.len() {
        return false;
    }
    let names = ["cpy", "inc", "dec", "jnz", "dec", "jnz"];
    let block = &program[i..i + 6];
    block.iter().zip(names).all(|(instruction, name)| instruction[0] == name)
        && block[0][2] == block[2][1]
        && block[2][1] == block[3][1]
        && block[3][2] == "-2"
        && block[4][1] == block[5][1]
        && block[5][2] == "-5"
}

fn toggle(instruction: &[String]) -> Vec<String> {
    if instruction.len() == 2 {
        let name = if instruction[0] == "inc" { "dec" } else { "inc" };
        return vec![name.to_string(), instruction[1].clone()];
    }
    let name = if instruction[0] == "jnz" { "cpy" } else { "jnz" };
    vec![name.to_string(), instruction[1].clone(), instruction[2].clone()]
}

fn run(file_content: &str, a: i64) -> i64 {
    let mut program = parse_program(file_content); // tgl changes it
    let mut registers = [a, 0, 0, 0];
    let mut i: i64 = 0;
    while (i as usize) < program.len() {
        let index = i as usize;
        if is_multiply_loop(&program, index) {
            let target = register(&program[index + 1][1]).unwrap();
            let inner = register(&program[index][2]).unwrap();
            let outer = register(&program[index + 4][1]).unwrap();
            registers[target] += value(&registers, &program[index][1]) * registers[outer];
            registers[inner] = 0;
            registers[outer] = 0;
            i += 6;
            continue;
        }

        if is_add_loop(&program, index) {
            let target = register(&program[index][1]).unwrap();
            let counter = register(&program[index + 1][1]).unwrap();
            registers[target] += registers[counter];
            registers[counter] = 0;
            i += 3;
            continue;
        }

        let instruction = program[index].clone();
        match instruction[0].as_str() {
            "cpy" => {
                // A toggled instruction can be invalid
                if let Some(target) = register(&instruction[2]) {
                    registers[target] = value(&registers, &instruction[1]);
                }
            }
            "inc" => registers[register(&instruction[1]).unwrap()] += 1,
            "dec" => registers[register(&instruction[1]).unwrap()] -= 1,
            "jnz" => {
                if value(&registers, &instruction[1]) != 0 {
                    i += value(&registers, &instruction[2]);
                    continue;
                }
            }
            _ => {
                // tgl
                let target = i + value(&registers, &instruction[1]);
                if target >= 0 && (target as usize) < program.len() {
                    program[target as usize] = toggle(&program[target as usize]);
                }
            }
        }
        i += 1;
    }
    registers[0]
}

fn main() {
    let file_content = read_text();

    println!("Part 1 res: {}", run(&file_content, 7));
    println!("Part 2 res: {}", run(&file_content, 12));
}
