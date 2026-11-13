use std::collections::{HashMap, HashSet, VecDeque};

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

type Point = (i32, i32);

const MOVES: [(i64, i32, i32); 4] = [(1, 0, -1), (2, 0, 1), (3, -1, 0), (4, 1, 0)];

fn opposite(command: i64) -> i64 {
    match command {
        1 => 2,
        2 => 1,
        3 => 4,
        _ => 3,
    }
}

fn send(droid: &mut Intcode, command: i64) -> i64 {
    droid.inputs.push_back(command);
    droid.run();
    *droid.outputs.last().unwrap()
}

fn explore(droid: &mut Intcode, open_cells: &mut HashSet<Point>, oxygen: &mut Point, x: i32, y: i32) {
    // Depth first, walking back after every open cell, to know the whole map
    for (command, dx, dy) in MOVES {
        let cell = (x + dx, y + dy);
        if open_cells.contains(&cell) {
            continue;
        }
        let status = send(droid, command);
        if status == 0 {
            continue;
        }
        open_cells.insert(cell);
        if status == 2 {
            *oxygen = cell;
        }
        explore(droid, open_cells, oxygen, cell.0, cell.1);
        send(droid, opposite(command));
    }
}

fn distances_from(open_cells: &HashSet<Point>, start: Point) -> HashMap<Point, i32> {
    let mut distances = HashMap::from([(start, 0)]);
    let mut queue = VecDeque::from([start]);
    while let Some((x, y)) = queue.pop_front() {
        for (_, dx, dy) in MOVES {
            let cell = (x + dx, y + dy);
            if open_cells.contains(&cell) && !distances.contains_key(&cell) {
                distances.insert(cell, distances[&(x, y)] + 1);
                queue.push_back(cell);
            }
        }
    }
    distances
}

fn main() {
    let mut droid = Intcode::new(&parse_program(&read_text()));
    let mut open_cells = HashSet::from([(0, 0)]);
    let mut oxygen = (0, 0);

    explore(&mut droid, &mut open_cells, &mut oxygen, 0, 0);
    let part_1_res = distances_from(&open_cells, (0, 0))[&oxygen];
    let part_2_res = *distances_from(&open_cells, oxygen).values().max().unwrap();

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
