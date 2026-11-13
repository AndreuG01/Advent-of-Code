use std::collections::{HashMap, VecDeque};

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

const FONT: [(&str, char); 18] = [
    (".##.#..##..######..##..#", 'A'), ("###.#..####.#..##..####.", 'B'), (".##.#..##...#...#..#.##.", 'C'),
    ("#####...###.#...#...####", 'E'), ("#####...###.#...#...#...", 'F'), (".##.#..##...#.###..#.###", 'G'),
    ("#..##..######..##..##..#", 'H'), (".###..#...#...#...#..###", 'I'), ("..##...#...#...##..#.##.", 'J'),
    ("#..##.#.##..#.#.#.#.#..#", 'K'), ("#...#...#...#...#...####", 'L'), (".##.#..##..##..##..#.##.", 'O'),
    ("###.#..##..####.#...#...", 'P'), ("###.#..##..####.#.#.#..#", 'R'), (".####...#....##....####.", 'S'),
    ("#..##..##..##..##..#.##.", 'U'), ("#...#....#.#..#...#...#.", 'Y'), ("####...#..#..#..#...####", 'Z'),
];

fn read_letters(image: &[Vec<char>]) -> String {
    // Letters are 4 wide and 6 tall, with 1 empty column between them
    let mut letters = String::new();
    for start in (0..image[0].len()).step_by(5) {
        let mut shape = String::new();
        for row in image {
            for column in start..start + 4 {
                shape.push(*row.get(column).unwrap_or(&'.'));
            }
        }
        if shape.contains('#') {
            letters.push(FONT.iter().find(|(key, _)| *key == shape).map_or('?', |(_, letter)| *letter));
        }
    }
    letters
}

fn paint(program: &[i64], start_colour: i64) -> HashMap<(i32, i32), i64> {
    let mut robot = Intcode::new(program);
    let mut panels = HashMap::new();
    panels.insert((0, 0), start_colour);
    let (mut x, mut y) = (0, 0);
    let (mut dx, mut dy) = (0, -1);
    while !robot.halted {
        robot.inputs.push_back(*panels.get(&(x, y)).unwrap_or(&0));
        robot.run();
        let size = robot.outputs.len();
        let (colour, turn) = (robot.outputs[size - 2], robot.outputs[size - 1]);
        panels.insert((x, y), colour);
        // y grows downwards
        (dx, dy) = if turn == 1 { (-dy, dx) } else { (dy, -dx) };
        x += dx;
        y += dy;
    }
    panels
}

fn main() {
    let program = parse_program(&read_text());

    let part_1_res = paint(&program, 0).len();

    let panels = paint(&program, 1);
    let white: Vec<(i32, i32)> = panels.iter().filter(|(_, colour)| **colour == 1).map(|(panel, _)| *panel).collect();
    let min_x = white.iter().map(|panel| panel.0).min().unwrap();
    let min_y = white.iter().map(|panel| panel.1).min().unwrap();
    let max_x = white.iter().map(|panel| panel.0).max().unwrap();
    let mut image = vec![];
    for y in min_y..min_y + 6 {
        image.push((min_x..=max_x).map(|x| if panels.get(&(x, y)) == Some(&1) { '#' } else { '.' }).collect::<Vec<char>>());
    }
    let part_2_res = read_letters(&image);

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
