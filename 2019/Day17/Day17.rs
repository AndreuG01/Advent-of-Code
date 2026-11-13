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

fn is_scaffold(view: &[Vec<char>], x: i32, y: i32) -> bool {
    0 <= y && (y as usize) < view.len() && 0 <= x && (x as usize) < view[y as usize].len() && view[y as usize][x as usize] != '.'
}

fn find_path(view: &[Vec<char>]) -> Vec<String> {
    // Walk straight for as long as possible, then turn to the only way left
    let (mut x, mut y) = (0, 0);
    for (row, line) in view.iter().enumerate() {
        for (column, &c) in line.iter().enumerate() {
            if c == '^' {
                x = column as i32;
                y = row as i32;
            }
        }
    }
    let (mut dx, mut dy) = (0, -1);
    let mut path = vec![];
    loop {
        // y grows downwards
        let left = (dy, -dx);
        let right = (-dy, dx);
        let turn;
        if is_scaffold(view, x + left.0, y + left.1) {
            turn = 'L';
            (dx, dy) = left;
        } else if is_scaffold(view, x + right.0, y + right.1) {
            turn = 'R';
            (dx, dy) = right;
        } else {
            return path;
        }
        let mut steps = 0;
        while is_scaffold(view, x + dx, y + dy) {
            x += dx;
            y += dy;
            steps += 1;
        }
        path.push(format!("{},{}", turn, steps));
    }
}

fn compress(path: &[String], position: usize, routine: &mut Vec<String>, functions: &mut Vec<Vec<String>>) -> bool {
    // Tries every way of splitting the path in at most 3 functions of 20 characters
    if position == path.len() {
        return true;
    }
    if routine.len() == 10 {
        return false;
    }
    let names = ["A", "B", "C"];
    for i in 0..functions.len() {
        let function = functions[i].clone();
        if path[position..].starts_with(&function) {
            routine.push(names[i].to_string());
            if compress(path, position + function.len(), routine, functions) {
                return true;
            }
            routine.pop();
        }
    }
    if functions.len() < 3 {
        for end in position + 1..=path.len() {
            let function = path[position..end].to_vec();
            if function.join(",").len() > 20 {
                break;
            }
            routine.push(names[functions.len()].to_string());
            functions.push(function);
            if compress(path, end, routine, functions) {
                return true;
            }
            functions.pop();
            routine.pop();
        }
    }
    false
}

fn main() {
    let program = parse_program(&read_text());

    let mut camera = Intcode::new(&program);
    camera.run();
    let text: String = camera.outputs.iter().map(|&value| value as u8 as char).collect();
    let view: Vec<Vec<char>> = text.trim().lines().map(|line| line.chars().collect()).collect();

    let mut part_1_res = 0;
    for y in 0..view.len() as i32 {
        for x in 0..view[y as usize].len() as i32 {
            let neighbours = [(x, y), (x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)];
            if neighbours.iter().all(|cell| is_scaffold(&view, cell.0, cell.1)) {
                part_1_res += x * y;
            }
        }
    }

    let mut routine = vec![];
    let mut functions = vec![];
    compress(&find_path(&view), 0, &mut routine, &mut functions);
    let mut commands = routine.join(",") + "\n";
    for function in &functions {
        commands += &(function.join(",") + "\n");
    }
    commands += "n\n";

    let mut robot = Intcode::new(&program);
    robot.memory[0] = 2;
    robot.inputs.extend(commands.bytes().map(|c| c as i64));
    robot.run();
    let part_2_res = *robot.outputs.last().unwrap();

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
