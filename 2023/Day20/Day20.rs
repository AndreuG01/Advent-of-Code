use std::collections::{BTreeMap, HashMap, VecDeque};

fn gcd(a: u64, b: u64) -> u64 {
    if b == 0 { a } else { gcd(b, a % b) }
}

struct Machine<'a> {
    types: HashMap<&'a str, char>, // name -> '%', '&' or 'b'
    destinations: HashMap<&'a str, Vec<&'a str>>,
    flip_flops: HashMap<&'a str, bool>,
    memory: HashMap<&'a str, BTreeMap<&'a str, bool>>,
    feeder: Option<&'a str>,
    first_high: HashMap<&'a str, u64>, // input of the feeder -> first button press in which it sends a high pulse
}

impl<'a> Machine<'a> {
    // Returns the number of low and high pulses sent
    fn push_button(&mut self, press: u64) -> (u64, u64) {
        let (mut low, mut high) = (0, 0);
        let mut queue = VecDeque::from([("button", "broadcaster", false)]);
        while let Some((source, name, pulse)) = queue.pop_front() {
            if pulse {
                high += 1;
                if Some(name) == self.feeder {
                    self.first_high.entry(source).or_insert(press);
                }
            } else {
                low += 1;
            }

            let Some(module_type) = self.types.get(name) else {
                continue; // An untyped module, like output
            };

            let new_pulse = match module_type {
                'b' => pulse,
                '%' => {
                    if pulse {
                        continue;
                    }
                    let state = self.flip_flops.get_mut(name).unwrap();
                    *state = !*state;
                    *state
                }
                _ => {
                    let inputs = self.memory.get_mut(name).unwrap();
                    inputs.insert(source, pulse);
                    !inputs.values().all(|value| *value)
                }
            };

            for target in &self.destinations[name] {
                queue.push_back((name, *target, new_pulse));
            }
        }
        (low, high)
    }
}

fn main() {
    let path = std::env::args().nth(1).unwrap();
    let file_content = std::fs::read_to_string(path).unwrap();

    let mut machine = Machine {
        types: HashMap::new(),
        destinations: HashMap::new(),
        flip_flops: HashMap::new(),
        memory: HashMap::new(),
        feeder: None,
        first_high: HashMap::new(),
    };

    for line in file_content.lines() {
        let (mut name, targets) = line.split_once(" -> ").unwrap();
        if name == "broadcaster" {
            machine.types.insert(name, 'b');
        } else {
            let module_type = name.chars().next().unwrap();
            name = &name[1..];
            machine.types.insert(name, module_type);
            if module_type == '%' {
                machine.flip_flops.insert(name, false);
            } else {
                machine.memory.insert(name, BTreeMap::new());
            }
        }
        machine.destinations.insert(name, targets.split(", ").collect());
    }

    let wires: Vec<(&str, &str)> = machine.destinations.iter().flat_map(|(name, targets)| targets.iter().map(|target| (*name, *target))).collect();
    for (name, target) in wires {
        if let Some(inputs) = machine.memory.get_mut(target) {
            inputs.insert(name, false);
        }
        if target == "rx" {
            machine.feeder = Some(name);
        }
    }

    let (mut total_low, mut total_high) = (0, 0);
    for press in 1..=1000 {
        let (low, high) = machine.push_button(press);
        total_low += low;
        total_high += high;
    }
    let part_1_res = total_low * total_high;

    // The examples have no rx module
    let mut part_2_res = 0;
    if let Some(feeder) = machine.feeder {
        let mut press = 1000;
        while machine.first_high.len() < machine.memory[feeder].len() {
            press += 1;
            machine.push_button(press);
        }
        part_2_res = machine.first_high.values().fold(1, |res, value| res / gcd(res, *value) * value);
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
