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

fn sum_of_divisors(number: i64) -> i64 {
    (1..=number).filter(|i| number % i == 0).sum()
}

fn run(program: &[(String, i64, i64, i64)], ip_register: usize, first_register: i64) -> i64 {
    let mut registers = vec![first_register, 0, 0, 0, 0, 0];
    let mut ip: i64 = 0;
    let mut steps = 0;
    while 0 <= ip && ip < program.len() as i64 {
        // The program jumps to the end to prepare a number, comes back to
        // instruction 1 and then adds up the divisors of that number with two
        // nested loops: far too slow to run, so do it directly
        if ip == 1 && steps > 1 {
            return sum_of_divisors(*registers.iter().max().unwrap());
        }

        registers[ip_register] = ip;
        let (name, a, b, c) = &program[ip as usize];
        registers[*c as usize] = operate(name, &registers, *a, *b);
        ip = registers[ip_register] + 1;
        steps += 1;
    }
    registers[0]
}

fn main() {
    let file_content = read_text();
    let lines: Vec<&str> = file_content.lines().collect();
    let ip_register = numbers_in(lines[0])[0] as usize;
    let program: Vec<(String, i64, i64, i64)> = lines[1..]
        .iter()
        .map(|line| {
            let numbers = numbers_in(line);
            (line[..4].to_string(), numbers[0], numbers[1], numbers[2])
        })
        .collect();

    println!("Part 1 res: {}", run(&program, ip_register, 0));
    println!("Part 2 res: {}", run(&program, ip_register, 1));
}
