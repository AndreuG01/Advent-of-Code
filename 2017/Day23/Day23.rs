use std::collections::HashMap;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn value_of(registers: &HashMap<String, i64>, operand: &str) -> i64 {
    match operand.parse() {
        Ok(number) => number,
        Err(_) => *registers.get(operand).unwrap_or(&0),
    }
}

fn run(program: &[Vec<String>], a: i64, stop: i64) -> (HashMap<String, i64>, i32) {
    let mut registers = HashMap::new();
    registers.insert("a".to_string(), a);
    let mut position: i64 = 0;
    let mut mul_count = 0;
    while position >= 0 && (position as usize) < program.len() && position != stop {
        let instruction = &program[position as usize];
        let x = &instruction[1];
        let y = value_of(&registers, &instruction[2]);
        match instruction[0].as_str() {
            "set" => {
                registers.insert(x.clone(), y);
            }
            "sub" => *registers.entry(x.clone()).or_insert(0) -= y,
            "mul" => {
                *registers.entry(x.clone()).or_insert(0) *= y;
                mul_count += 1;
            }
            _ => {
                if value_of(&registers, x) != 0 {
                    position += y;
                    continue;
                }
            }
        }
        position += 1;
    }
    (registers, mul_count)
}

fn is_prime(number: i64) -> bool {
    let mut divisor = 2;
    while divisor * divisor <= number {
        if number % divisor == 0 {
            return false;
        }
        divisor += 1;
    }
    true
}

fn main() {
    let file_content = read_text();
    let program: Vec<Vec<String>> =
        file_content.lines().map(|line| line.split_whitespace().map(String::from).collect()).collect();

    let part_1_res = run(&program, 0, -1).1;
    let mut part_2_res = 0;

    // Part 2: the first 8 instructions set b and c. The rest is two slow nested loops
    // that set f to 0 when b is not prime, then add 1 to h and move b forward until it
    // reaches c. So h ends as the count of non primes from b to c, in jumps of the
    // value in the instruction before the last ("sub b -17").
    let registers = run(&program, 1, 8).0;
    let jump: i64 = -program[program.len() - 2][2].parse::<i64>().unwrap();
    let mut number = registers["b"];
    while number <= registers["c"] {
        if !is_prime(number) {
            part_2_res += 1;
        }
        number += jump;
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
