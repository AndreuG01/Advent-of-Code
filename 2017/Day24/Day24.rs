fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

struct Bridges {
    components: Vec<(i32, i32)>,
    used: Vec<bool>,
    part_1_res: i32,
    longest: i32,
    part_2_res: i32,
}

impl Bridges {
    fn build(&mut self, port: i32, length: i32, strength: i32) {
        self.part_1_res = self.part_1_res.max(strength);
        if (length, strength) > (self.longest, self.part_2_res) {
            self.longest = length;
            self.part_2_res = strength;
        }

        for i in 0..self.components.len() {
            let (a, b) = self.components[i];
            if self.used[i] || (port != a && port != b) {
                continue;
            }
            self.used[i] = true;
            self.build(if port == a { b } else { a }, length + 1, strength + a + b);
            self.used[i] = false;
        }
    }
}

fn main() {
    let file_content = read_text();

    let components: Vec<(i32, i32)> = file_content
        .lines()
        .map(|line| {
            let (a, b) = line.split_once('/').unwrap();
            (a.parse().unwrap(), b.parse().unwrap())
        })
        .collect();
    let used = vec![false; components.len()];

    let mut bridges = Bridges { components, used, part_1_res: 0, longest: 0, part_2_res: 0 };
    bridges.build(0, 0, 0);

    println!("Part 1 res: {}", bridges.part_1_res);
    println!("Part 2 res: {}", bridges.part_2_res);
}
