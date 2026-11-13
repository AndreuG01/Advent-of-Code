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

fn run(program: &[Vec<String>], c: i64) -> i64 {
    let mut registers = [0, 0, c, 0];
    let mut i: i64 = 0;
    while (i as usize) < program.len() {
        let index = i as usize;
        if is_add_loop(program, index) {
            let target = register(&program[index][1]).unwrap();
            let counter = register(&program[index + 1][1]).unwrap();
            registers[target] += registers[counter];
            registers[counter] = 0;
            i += 3;
            continue;
        }

        let instruction = &program[index];
        match instruction[0].as_str() {
            "cpy" => registers[register(&instruction[2]).unwrap()] = value(&registers, &instruction[1]),
            "inc" => registers[register(&instruction[1]).unwrap()] += 1,
            "dec" => registers[register(&instruction[1]).unwrap()] -= 1,
            _ => {
                if value(&registers, &instruction[1]) != 0 {
                    i += value(&registers, &instruction[2]);
                    continue;
                }
            }
        }
        i += 1;
    }
    registers[0]
}

fn main() {
    let program = parse_program(&read_text());

    println!("Part 1 res: {}", run(&program, 0));
    println!("Part 2 res: {}", run(&program, 1));
}
