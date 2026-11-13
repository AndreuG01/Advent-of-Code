use std::cmp::Reverse;
use std::collections::{BinaryHeap, HashMap};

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

struct Cave {
    depth: i64,
    target: (i64, i64),
    erosion_levels: HashMap<(i64, i64), i64>,
}

impl Cave {
    fn erosion(&mut self, x: i64, y: i64) -> i64 {
        if let Some(&level) = self.erosion_levels.get(&(x, y)) {
            return level;
        }
        let geologic = if (x, y) == (0, 0) || (x, y) == self.target {
            0
        } else if y == 0 {
            x * 16807
        } else if x == 0 {
            y * 48271
        } else {
            self.erosion(x - 1, y) * self.erosion(x, y - 1)
        };
        let level = (geologic + self.depth) % 20183;
        self.erosion_levels.insert((x, y), level);
        level
    }

    fn region(&mut self, x: i64, y: i64) -> i64 {
        self.erosion(x, y) % 3
    }
}

fn main() {
    let numbers = numbers_in(&read_text());
    let target = (numbers[1], numbers[2]);
    let mut cave = Cave { depth: numbers[0], target, erosion_levels: HashMap::new() };

    // Each region type forbids the tool with its same number
    const TORCH: i64 = 1;

    // Build the map row by row, so the recursion above stays shallow
    let mut part_1_res = 0;
    for y in 0..=target.1 {
        for x in 0..=target.0 {
            part_1_res += cave.region(x, y);
        }
    }

    // Dijkstra over (x, y, tool)
    let start = (0, 0, TORCH);
    let mut times = HashMap::from([(start, 0)]);
    let mut queue = BinaryHeap::from([Reverse((0, start))]);
    let mut part_2_res = 0;
    while let Some(Reverse((time, state))) = queue.pop() {
        if state == (target.0, target.1, TORCH) {
            part_2_res = time;
            break;
        }
        if time > times[&state] {
            continue;
        }

        let (x, y, tool) = state;
        // Change to the other tool allowed here
        let mut moves = vec![(time + 7, (x, y, 3 - cave.region(x, y) - tool))];
        for (nx, ny) in [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)] {
            if nx >= 0 && ny >= 0 && cave.region(nx, ny) != tool {
                moves.push((time + 1, (nx, ny, tool)));
            }
        }

        for (new_time, new_state) in moves {
            if new_time < *times.get(&new_state).unwrap_or(&i64::MAX) {
                times.insert(new_state, new_time);
                queue.push(Reverse((new_time, new_state)));
            }
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
