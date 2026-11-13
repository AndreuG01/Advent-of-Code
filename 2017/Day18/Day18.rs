use std::collections::{HashMap, VecDeque};

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

type Registers = HashMap<String, i64>;

struct Program {
    registers: Registers,
    position: i64,
    queue: VecDeque<i64>,
    sent: i32,
}

fn new_program(program_id: i64) -> Program {
    let mut registers = HashMap::new();
    registers.insert("p".to_string(), program_id);
    Program { registers, position: 0, queue: VecDeque::new(), sent: 0 }
}

fn value_of(registers: &Registers, operand: &str) -> i64 {
    match operand.parse() {
        Ok(number) => number,
        Err(_) => *registers.get(operand).unwrap_or(&0),
    }
}

// set, add, mul and mod work the same in both parts
fn arithmetic(registers: &mut Registers, name: &str, x: &str, y: i64) {
    let register = registers.entry(x.to_string()).or_insert(0);
    match name {
        "set" => *register = y,
        "add" => *register += y,
        "mul" => *register *= y,
        _ => *register = register.rem_euclid(y),
    }
}

fn recover_frequency(program: &[Vec<String>]) -> i64 {
    let mut registers = HashMap::new();
    let mut position: i64 = 0;
    let mut last_sound = 0;
    while position >= 0 && (position as usize) < program.len() {
        let instruction = &program[position as usize];
        let (name, x) = (instruction[0].as_str(), instruction[1].as_str());
        let y = if instruction.len() > 2 { value_of(&registers, &instruction[2]) } else { 0 };
        match name {
            "snd" => last_sound = value_of(&registers, x),
            "rcv" => {
                if value_of(&registers, x) != 0 {
                    return last_sound;
                }
            }
            "jgz" => {
                if value_of(&registers, x) > 0 {
                    position += y;
                    continue;
                }
            }
            _ => arithmetic(&mut registers, name, x, y),
        }
        position += 1;
    }
    last_sound
}

fn run_until_blocked(program: &[Vec<String>], me: &mut Program, other: &mut Program) -> i32 {
    let mut executed = 0;
    while me.position >= 0 && (me.position as usize) < program.len() {
        let instruction = &program[me.position as usize];
        let (name, x) = (instruction[0].as_str(), instruction[1].as_str());
        let y = if instruction.len() > 2 { value_of(&me.registers, &instruction[2]) } else { 0 };
        match name {
            "snd" => {
                other.queue.push_back(value_of(&me.registers, x));
                me.sent += 1;
            }
            "rcv" => match me.queue.pop_front() {
                Some(value) => {
                    me.registers.insert(x.to_string(), value);
                }
                None => return executed, // wait for the other program
            },
            "jgz" => {
                if value_of(&me.registers, x) > 0 {
                    me.position += y;
                    executed += 1;
                    continue;
                }
            }
            _ => arithmetic(&mut me.registers, name, x, y),
        }
        me.position += 1;
        executed += 1;
    }
    executed
}

fn main() {
    let file_content = read_text();
    let program: Vec<Vec<String>> =
        file_content.lines().map(|line| line.split_whitespace().map(String::from).collect()).collect();

    let part_1_res = recover_frequency(&program);

    // Take turns until neither program can move: that is the deadlock
    let mut program_0 = new_program(0);
    let mut program_1 = new_program(1);
    while run_until_blocked(&program, &mut program_0, &mut program_1)
        + run_until_blocked(&program, &mut program_1, &mut program_0)
        > 0
    {}
    let part_2_res = program_1.sent;

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
