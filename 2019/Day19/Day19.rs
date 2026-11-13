use std::collections::VecDeque;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn parse_program(text: &str) -> Vec<i64> {
    text.split(',').map(|value| value.parse().unwrap()).collect()
}

struct Intcode {
    memory: Vec<i64>,
    ip: i64,
    base: i64,
    inputs: VecDeque<i64>,
    outputs: Vec<i64>,
    halted: bool,
}

impl Intcode {
    fn new(program: &[i64]) -> Intcode {
        Intcode { memory: program.to_vec(), ip: 0, base: 0, inputs: VecDeque::new(), outputs: vec![], halted: false }
    }

    fn get(&self, address: i64) -> i64 {
        if (address as usize) < self.memory.len() { self.memory[address as usize] } else { 0 }
    }

    fn set(&mut self, address: i64, value: i64) {
        let address = address as usize;
        if address >= self.memory.len() {
            self.memory.resize(address + 1, 0);
        }
        self.memory[address] = value;
    }

    fn address(&self, offset: u32) -> i64 {
        // The digits above the opcode give the mode of each parameter
        let mode = self.get(self.ip) / 10_i64.pow(offset + 1) % 10;
        match mode {
            0 => self.get(self.ip + offset as i64),
            1 => self.ip + offset as i64,
            _ => self.base + self.get(self.ip + offset as i64),
        }
    }

    fn run(&mut self) {
        // Runs until the program halts, or until it needs an input it doesn't have
        loop {
            let opcode = self.get(self.ip) % 100;
            match opcode {
                99 => {
                    self.halted = true;
                    return;
                }
                1 | 2 | 7 | 8 => {
                    let a = self.get(self.address(1));
                    let b = self.get(self.address(2));
                    let value = match opcode {
                        1 => a + b,
                        2 => a * b,
                        7 => (a < b) as i64,
                        _ => (a == b) as i64,
                    };
                    self.set(self.address(3), value);
                    self.ip += 4;
                }
                3 => {
                    if self.inputs.is_empty() {
                        return;
                    }
                    let value = self.inputs.pop_front().unwrap();
                    self.set(self.address(1), value);
                    self.ip += 2;
                }
                4 => {
                    self.outputs.push(self.get(self.address(1)));
                    self.ip += 2;
                }
                5 | 6 => {
                    let condition = self.get(self.address(1)) != 0;
                    if condition == (opcode == 5) {
                        self.ip = self.get(self.address(2));
                    } else {
                        self.ip += 3;
                    }
                }
                _ => {
                    self.base += self.get(self.address(1));
                    self.ip += 2;
                }
            }
        }
    }
}

fn in_beam(program: &[i64], x: i64, y: i64) -> bool {
    let mut drone = Intcode::new(program);
    drone.inputs.extend([x, y]);
    drone.run();
    *drone.outputs.last().unwrap() == 1
}

fn main() {
    let program = parse_program(&read_text());

    let mut part_1_res = 0;
    for x in 0..50 {
        for y in 0..50 {
            if in_beam(&program, x, y) {
                part_1_res += 1;
            }
        }
    }

    // Follow the lower edge of the beam. The square fits when the corner 99 to the
    // right and 99 up from that edge is still in the beam
    let (mut x, mut y) = (0, 100);
    let part_2_res;
    loop {
        while !in_beam(&program, x, y) {
            x += 1;
        }
        if in_beam(&program, x + 99, y - 99) {
            part_2_res = x * 10000 + y - 99;
            break;
        }
        y += 1;
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
