use std::collections::{HashSet, VecDeque};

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

// Taking any of these ends the game
const DANGEROUS: [&str; 5] = ["infinite loop", "molten lava", "photons", "giant electromagnet", "escape pod"];

fn opposite(direction: &str) -> &'static str {
    match direction {
        "north" => "south",
        "south" => "north",
        "east" => "west",
        _ => "east",
    }
}

fn send(droid: &mut Intcode, command: &str) -> String {
    if !command.is_empty() {
        droid.inputs.extend(command.bytes().map(|c| c as i64));
        droid.inputs.push_back(10);
    }
    droid.run();
    let text: String = droid.outputs.iter().map(|&value| value as u8 as char).collect();
    droid.outputs.clear();
    text
}

fn parse_room(text: &str) -> (String, Vec<String>, Vec<String>) {
    let mut name = String::new();
    let mut doors = vec![];
    let mut items = vec![];
    let mut in_items = false;
    for line in text.lines() {
        if line.starts_with("== ") {
            name = line[3..line.len() - 3].to_string();
        } else if line == "Doors here lead:" {
            in_items = false;
        } else if line == "Items here:" {
            in_items = true;
        } else if let Some(entry) = line.strip_prefix("- ") {
            if in_items {
                items.push(entry.to_string());
            } else {
                doors.push(entry.to_string());
            }
        }
    }
    (name, doors, items)
}

struct Explorer {
    droid: Intcode,
    visited: HashSet<String>,
    carried: Vec<String>,
    checkpoint_path: Vec<String>,
    floor_direction: String,
}

fn explore(explorer: &mut Explorer, text: &str, path: &[String]) {
    // Walks every room picking up everything safe, and comes back
    let (name, doors, items) = parse_room(text);
    explorer.visited.insert(name.clone());
    for item in items {
        if !DANGEROUS.contains(&item.as_str()) {
            send(&mut explorer.droid, &format!("take {}", item));
            explorer.carried.push(item);
        }
    }
    if name == "Security Checkpoint" {
        // The only door that isn't the way back goes to the floor that weighs us
        explorer.checkpoint_path = path.to_vec();
        let back = opposite(path.last().unwrap());
        explorer.floor_direction = doors.iter().find(|door| *door != back).unwrap().clone();
        return;
    }
    for door in &doors {
        if !path.is_empty() && door == opposite(path.last().unwrap()) {
            continue;
        }
        let next_room = send(&mut explorer.droid, door);
        if !explorer.visited.contains(&parse_room(&next_room).0) {
            let mut next_path = path.to_vec();
            next_path.push(door.clone());
            explore(explorer, &next_room, &next_path);
        }
        send(&mut explorer.droid, opposite(door));
    }
}

fn main() {
    let droid = Intcode::new(&parse_program(&read_text()));
    let mut explorer = Explorer { droid, visited: HashSet::new(), carried: vec![], checkpoint_path: vec![], floor_direction: String::new() };

    let first_room = send(&mut explorer.droid, "");
    explore(&mut explorer, &first_room, &[]);
    let Explorer { mut droid, carried, checkpoint_path, floor_direction, .. } = explorer;
    for direction in &checkpoint_path {
        send(&mut droid, direction);
    }

    // Try every combination of items on the floor
    for item in &carried {
        send(&mut droid, &format!("drop {}", item));
    }
    let mut part_1_res = "0".to_string();
    let mut holding = 0;
    for combination in 0..1 << carried.len() {
        for (i, item) in carried.iter().enumerate() {
            let wanted = combination >> i & 1 == 1;
            let held = holding >> i & 1 == 1;
            if held && !wanted {
                send(&mut droid, &format!("drop {}", item));
            }
            if wanted && !held {
                send(&mut droid, &format!("take {}", item));
            }
        }
        holding = combination;
        let text = send(&mut droid, &floor_direction);
        if let Some(found) = text.find("typing ") {
            part_1_res = text[found + 7..].split(' ').next().unwrap().to_string();
            break;
        }
    }

    // Part 2 has no puzzle: its star only needs the other 49 stars
    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: Merry Christmas");
}
